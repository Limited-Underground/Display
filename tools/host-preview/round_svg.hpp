#pragma once

#include <string>
#include "opengauge/gauge_renderer.hpp"
#include "opengauge/gauge_round_render_plan.hpp"

// Host-only reference pixels. std::string/streams are deliberately outside
// firmware: this does not define an MCU framebuffer or allocation policy.
namespace opengauge::host_preview {

std::string escape_xml(const std::string& text);
std::string format_milli(std::int64_t raw);
const char* state_name(display::GaugeValueState state);
bool render_round_svg(const display::GaugeDashboardFrame& frame,
                      std::string& output);

class SvgRenderer final : public display::GaugeRenderer {
public:
    bool is_running() const override { return running_; }
    display::GaugeRendererError start() override;
    void stop() override;
    display::GaugeRendererOfferResult offer(
        const display::GaugeDashboardFrame& frame) override;
    display::GaugeRendererServiceResult service(std::uint64_t now_ms) override;
    const std::string& front() const { return front_; }

private:
    bool running_{false};
    bool pending_{false};
    bool has_time_{false};
    std::uint64_t last_time_{0};
    std::string queued_{};
    std::string front_{};
};
}  // namespace opengauge::host_preview
