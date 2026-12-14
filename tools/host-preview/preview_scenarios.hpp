#pragma once

#include <array>
#include <stdexcept>
#include <string>
#include <vector>
#include "fake_esp_now_transport.hpp"
#include "fake_gauge_layout_storage.hpp"
#include "opengauge/gauge_renderer_runtime.hpp"
#include "round_svg.hpp"

namespace opengauge::host_preview {
inline void require(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
inline wireless::PeerAddress peer(std::uint8_t suffix) {
    return {{0x02, 0, 0, 0, 0, suffix}};  // Synthetic, locally administered.
}
inline configuration::GaugeLayout preview_layout() {
    configuration::GaugeLayout result{};
    result.generation = 1;
    result.layout_id = 1;
    result.brightness_percent = 60;
    result.theme = configuration::GaugeTheme::dark;
    result.widget_count = 3;
    constexpr std::array<const char*, 3> labels{{"ENGINE", "COOLANT", "SPEED"}};
    constexpr std::array<display::GaugeWidgetKind, 3> kinds{{
        display::GaugeWidgetKind::numeric, display::GaugeWidgetKind::needle,
        display::GaugeWidgetKind::bar}};
    for (std::size_t i = 0; i < 3; ++i) {
        auto& widget = result.widgets[i];
        widget.widget_id = static_cast<std::uint16_t>(i + 1);
        widget.signal_code = static_cast<wireless::TelemetrySignalCode>(i + 1);
        widget.kind = kinds[i];
        widget.stale_after_ms = 1000;  // Synthetic demonstration threshold only.
        require(display::make_gauge_widget_label(labels[i], widget.label) ==
                display::GaugeViewModelError::none, "label");
        if (i != 0) widget.scale_max_raw = i == 1 ? 150000 : 50000;
    }
    return result;
}
inline wireless::TelemetryBatch preview_batch(std::uint32_t session,
    std::uint32_t sequence, telemetry::SignalQuality quality = telemetry::SignalQuality::valid,
    std::uint8_t count = 3) {
    wireless::TelemetryBatch result{};
    result.gateway_id = 10;
    result.boot_session_id = session;
    result.sequence = sequence;
    result.signal_count = count;
    constexpr std::array<std::int64_t, 3> values{{1500000, 87500, 12345}};
    for (std::size_t i = 0; i < count; ++i) {
        auto& signal = result.signals[i];
        signal.code = static_cast<wireless::TelemetrySignalCode>(i + 1);
        const auto* descriptor = wireless::telemetry_signal_descriptor(signal.code);
        require(descriptor != nullptr, "descriptor");
        signal.unit = descriptor->unit;
        signal.quality = quality;
        const bool present = quality == telemetry::SignalQuality::valid ||
                             quality == telemetry::SignalQuality::suspect;
        signal.value = {descriptor->value_type, present ? values[i] : 0, present};
    }
    return result;
}
struct Snapshot {
    std::string title;
    std::string note;
    std::uint64_t time_ms;
    display::GaugeDashboardFrame frame;
    display::GaugeRendererRuntimeCycleResult cycle;
    std::string svg;
};
struct Scenario {
    configuration::test_support::FakeGaugeLayoutStorage storage{};
    configuration::GaugeLayoutStore store{storage};
    wireless::test_support::FakeEspNowTransport gateway{}, gauge{};
    wireless::GaugeTelemetryReceiver receiver{gauge};
    display::GaugeViewModel view{receiver};
    display::GaugeDashboardLoop dashboard{store, receiver, view};
    SvgRenderer renderer{};
    display::GaugeRendererRuntime runtime{dashboard, renderer};
    configuration::GaugeLayout layout{preview_layout()};

    Scenario() {
        require(gateway.start(peer(1), {6, true}) == wireless::EspNowError::none, "gateway start");
        require(gauge.start(peer(2), {6, true}) == wireless::EspNowError::none, "gauge start");
        require(gateway.add_peer({peer(2), 6, true}) == wireless::EspNowError::none, "gateway peer");
        require(gauge.add_peer({peer(1), 6, true}) == wireless::EspNowError::none, "gauge peer");
        gateway.connect(gauge);
        require(runtime.start({layout, {peer(1), 10, 6, 4}}).started(), "runtime start");
    }
    void deliver(wireless::TelemetryBatch batch, std::uint64_t now, bool corrupt = false) {
        std::array<std::uint8_t, wireless::kTelemetryPacketBytes> bytes{};
        require(wireless::encode_telemetry_packet(batch, bytes.data(), bytes.size()).encoded(), "encode");
        if (corrupt) bytes[40] ^= 0x80;
        require(gateway.send(peer(2), {bytes.data(), bytes.size()}, now).accepted(), "send");
        gateway.service(now);  // Real fake transport requires explicit delivery service.
        require(gateway.poll_delivery().error == wireless::EspNowError::none, "delivery receipt");
    }
    Snapshot sample(const char* title, const char* note, std::uint64_t now) {
        const auto cycle = runtime.service(now);
        display::GaugeDashboardFrame frame{};
        require(dashboard.copy_frame(frame), "frame copy");
        require(cycle.renderer_service.frame_presented, "front frame presented");
        return {title, note, now, frame, cycle, renderer.front()};
    }
};
inline std::vector<Snapshot> run_scenarios() {
    using telemetry::SignalQuality;
    Scenario s;
    std::vector<Snapshot> result;
    result.push_back(s.sample("Startup", "No packet: every widget says NO DATA. Empty storage selects a visible settings-recovery warning.", 0));
    s.deliver(preview_batch(1, 1), 100);
    result.push_back(s.sample("Current telemetry", "Real OGT0 decode, receiver, dashboard, runtime and render plan. The transport and storage are host fakes.", 100));
    s.deliver(preview_batch(1, 2), 200, true);
    result.push_back(s.sample("Malformed packet rejected", "CRC failure preserves the last accepted data and its original freshness deadline.", 200));
    result.push_back(s.sample("Loss, before deadline", "No new packet. At age 999 ms, the configured 1000 ms deadline has not expired.", 1099));
    result.push_back(s.sample("Loss, exact deadline", "At age 1000 ms all measurements disappear. STALE and NO CURRENT VALUE replace every number.", 1100));
    s.deliver(preview_batch(1, 3), 1200);
    result.push_back(s.sample("Telemetry recovered", "A later valid packet restores measurements through the same pipeline.", 1200));
    s.deliver(preview_batch(1, 4, SignalQuality::error), 1300);
    result.push_back(s.sample("Sensor error", "Explicit error quality carries no value. Fault text does not rely on color.", 1300));
    s.deliver(preview_batch(1, 5, SignalQuality::suspect), 1400);
    result.push_back(s.sample("Suspect input", "The upstream model retains suspect values, but the render compiler strips them. No plausible measurement is drawn.", 1400));
    require(s.receiver.confirm_gateway_boot(10, 1, 2), "confirm simulated gateway restart");
    s.deliver(preview_batch(2, 1, SignalQuality::valid, 1), 1500);
    result.push_back(s.sample("Gateway restarted", "New session clears absent coolant and speed signals. Only the newly supplied engine value is current.", 1500));
    s.deliver(preview_batch(2, 2), 1600);
    result.push_back(s.sample("All sensors recovered", "Missing sensors return only when the new session supplies them.", 1600));
    s.runtime.stop();
    require(s.renderer.front().empty(), "stop clears pixels");
    s.layout.generation = 2;
    s.layout.theme = configuration::GaugeTheme::light;
    s.layout.brightness_percent = 45;
    require(s.store.save(s.layout).saved(), "save layout");
    ++s.layout.generation;
    require(s.store.save(s.layout).saved(), "redundant layout");
    require(s.runtime.start({preview_layout(), {peer(1), 10, 6, 4}}).started(), "restart");
    result.push_back(s.sample("Restart with saved settings", "Two fake storage slots reload the light theme and 45% brightness metadata. Old measurements do not survive restart. No physical brightness is controlled.", 1700));
    s.deliver(preview_batch(2, 3), 1800);
    result.push_back(s.sample("Saved view recovered", "New measurements appear with the restored layout. This proves host persistence logic, not NVS durability.", 1800));
    return result;
}
}  // namespace opengauge::host_preview
