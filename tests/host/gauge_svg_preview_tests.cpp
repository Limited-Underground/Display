#include <iostream>
#include <limits>
#include "preview_scenarios.hpp"

using namespace opengauge;
using namespace opengauge::host_preview;

int main() {
    try {
        const auto frames = run_scenarios();
        require(frames.size() == 12, "scenario count");
        require(frames[0].frame.widgets[0].state == display::GaugeValueState::missing, "startup missing");
        require(frames[1].svg.find(">1500</text>") != std::string::npos, "scaled rpm");
        require(frames[1].svg.find(">87.5</text>") != std::string::npos, "scaled coolant");
        require(frames[1].svg.find(">12.345</text>") != std::string::npos, "scaled speed");
        require(frames[2].cycle.dashboard.error == display::GaugeDashboardLoopError::receiver_service_failure, "malformed rejected");
        require(frames[2].frame.widgets[0].packet_sequence == 1, "bad packet cannot overwrite");
        require(frames[3].frame.widgets[0].state == display::GaugeValueState::valid, "deadline minus one");
        for (const auto& widget : frames[4].frame.widgets) {
            if (widget.widget_id == 0) continue;
            require(widget.state == display::GaugeValueState::stale && !widget.display_value.present, "exact stale deadline");
        }
        for (const auto index : {0U, 4U, 6U, 7U, 10U}) {
            require(frames[index].svg.find(">1500</text>") == std::string::npos, "noncurrent number suppressed");
            require(frames[index].svg.find("NO CURRENT VALUE") != std::string::npos, "explicit text warning");
        }
        require(frames[5].frame.widgets[0].state == display::GaugeValueState::valid, "loss recovery");
        require(frames[8].frame.widgets[0].boot_session_id == 2, "new gateway session");
        require(frames[8].frame.widgets[1].state == display::GaugeValueState::missing, "old session sensor cleared");
        require(frames[9].frame.widgets[1].state == display::GaugeValueState::valid, "sensor recovery");
        require(frames[10].frame.theme == configuration::GaugeTheme::light &&
                frames[10].frame.brightness_percent == 45 && frames[10].frame.layout_generation == 3, "saved metadata reload");
        require(!frames[10].frame.recovery_required, "two healthy settings slots");
        require(frames[11].svg.find(">1500</text>") != std::string::npos, "restart recovery");

        auto frame = frames[1].frame;
        std::string output = "untouched";
        auto bad = frame;
        bad.widgets[0].state = static_cast<display::GaugeValueState>(255);
        require(!render_round_svg(bad, output) && output == "untouched", "invalid frame atomic");
        for (const auto state : {display::GaugeValueState::missing, display::GaugeValueState::stale,
             display::GaugeValueState::unavailable, display::GaugeValueState::error,
             display::GaugeValueState::out_of_range, display::GaugeValueState::unknown,
             display::GaugeValueState::suspect}) {
            auto test = frame;
            test.widget_count = 1;
            test.widgets[0].state = state;
            test.widgets[0].attention_required = true;
            if (state != display::GaugeValueState::suspect) test.widgets[0].display_value = {test.widgets[0].display_value.type, 0, false};
            require(render_round_svg(test, output), "nonvalid state renders");
            require(output.find(state_name(state)) != std::string::npos &&
                    output.find(">1500</text>") == std::string::npos, "all nonvalid states fail visible");
        }
        require(display::make_gauge_widget_label("<script>&\"'", frame.widgets[0].label) == display::GaugeViewModelError::none, "printable test label");
        require(render_round_svg(frame, output), "escaped label render");
        require(output.find("<script>") == std::string::npos && output.find("&lt;script&gt;&amp;&quot;&apos;") != std::string::npos, "XML injection escaped");
        require(format_milli(-1) == "-0.001" && format_milli(-1000) == "-1" &&
                format_milli(std::numeric_limits<std::int64_t>::min()) == "-9223372036854775.808", "signed unit boundaries");
        for (std::uint8_t count = 1; count <= 8; ++count) {
            auto test = frames[1].frame;
            test.widget_count = count;
            for (std::size_t i = 0; i < count; ++i) {
                test.widgets[i] = frames[1].frame.widgets[0];
                test.widgets[i].widget_id = static_cast<std::uint16_t>(i + 1);
            }
            for (const auto theme : {configuration::GaugeTheme::dark, configuration::GaugeTheme::light, configuration::GaugeTheme::high_contrast}) {
                test.theme = theme;
                require(render_round_svg(test, output), "all layout capacities and themes render");
                require(output.size() < 16000, "bounded reference artifact");
            }
        }
        SvgRenderer renderer;
        require(!renderer.offer(frame).accepted(), "offer while stopped");
        require(renderer.start() == display::GaugeRendererError::none, "renderer start");
        require(renderer.offer(frame).accepted(), "renderer accepts copy");
        frame.widgets[0].display_value.raw_value = 999;
        require(renderer.offer(frame).error == display::GaugeRendererError::busy, "bounded pending queue");
        require(renderer.service(100).frame_presented && renderer.front().find(">1500</text>") != std::string::npos, "immutable offer ownership");
        const auto front = renderer.front();
        require(!renderer.offer(bad).accepted() && renderer.front() == front, "invalid offer preserves front");
        require(renderer.offer(frame).accepted(), "later frame queued");
        require(renderer.service(99).error == display::GaugeRendererError::clock_regression && renderer.front() == front, "clock regression preserves front and queue");
        require(renderer.service(101).frame_presented, "renderer retry");
        renderer.stop();
        require(renderer.front().empty() && !renderer.is_running(), "renderer stop clears view");
        Scenario clock;
        clock.sample("", "", 10);
        const auto clock_front = clock.renderer.front();
        require(clock.runtime.service(9).error == display::GaugeRendererRuntimeError::clock_regression &&
                clock.renderer.front() == clock_front, "runtime rejects backward clock");
        std::cout << "PASS: 12 integrated replay states; invalid inputs; all no-value states; XML escaping; numeric bounds; 24 layout/theme cases; renderer ownership/lifecycle/clock recovery\n";
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
