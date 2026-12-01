#include "round_svg.hpp"

#include <algorithm>
#include <cmath>
#include <locale>
#include <sstream>
#include <utility>

namespace opengauge::host_preview {
using namespace display;

std::string escape_xml(const std::string& text) {
    std::string out;
    for (const char ch : text) {
        switch (ch) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            case '\'': out += "&apos;"; break;
            default: out += ch; break;
        }
    }
    return out;
}

std::string format_milli(std::int64_t raw) {
    // Unsigned subtraction is defined even for INT64_MIN.
    const auto magnitude = raw < 0 ? std::uint64_t{0} -
        static_cast<std::uint64_t>(raw) : static_cast<std::uint64_t>(raw);
    std::string result = (raw < 0 ? "-" : "") +
        std::to_string(magnitude / 1000U);
    if (magnitude % 1000U != 0) {
        auto fraction = std::to_string(1000U + magnitude % 1000U).substr(1);
        while (fraction.back() == '0') fraction.pop_back();
        result += "." + fraction;
    }
    return result;
}

const char* state_name(GaugeValueState state) {
    switch (state) {
        case GaugeValueState::valid: return "CURRENT";
        case GaugeValueState::suspect: return "SUSPECT";
        case GaugeValueState::missing: return "NO DATA";
        case GaugeValueState::stale: return "STALE";
        case GaugeValueState::unavailable: return "UNAVAILABLE";
        case GaugeValueState::error: return "SENSOR ERROR";
        case GaugeValueState::out_of_range: return "OUT OF RANGE";
        case GaugeValueState::unknown: return "UNKNOWN";
    }
    return "UNKNOWN";
}

namespace {
const char* unit_name(telemetry::SignalUnit unit) {
    switch (unit) {
        case telemetry::SignalUnit::milli_celsius: return "C";
        case telemetry::SignalUnit::milli_revolutions_per_minute: return "rpm";
        case telemetry::SignalUnit::millimetres_per_second: return "m/s";
        case telemetry::SignalUnit::millivolt: return "V";
        default: return nullptr;  // Future units need an explicit formatting rule.
    }
}

void text(std::ostringstream& svg, double x, double y, unsigned size,
          const std::string& content, unsigned max_width, const char* color) {
    svg << "<text x=\"" << x << "\" y=\"" << y
        << "\" text-anchor=\"middle\" dominant-baseline=\"middle\""
        << " font-family=\"Arial,sans-serif\" font-size=\"" << size
        << "\" fill=\"" << color << "\"";
    // Bound long labels/values within their plan box without truncating digits.
    if (content.size() * size * 0.62 > max_width) {
        svg << " textLength=\"" << max_width
            << "\" lengthAdjust=\"spacingAndGlyphs\"";
    }
    svg << '>' << escape_xml(content) << "</text>";
}
}  // namespace

bool render_round_svg(const GaugeDashboardFrame& frame, std::string& output) {
    GaugeRoundRenderPlan plan{};
    if (!compile_gauge_round_render_plan(
            frame, kMaximumRoundGaugeRenderPrimitives, plan).compiled()) {
        return false;
    }
    const bool light = plan.theme == configuration::GaugeTheme::light;
    const bool contrast = plan.theme == configuration::GaugeTheme::high_contrast;
    const char* background = light ? "#f4f7fa" : "#10181e";
    const char* panel = light ? "#ffffff" : (contrast ? "#000000" : "#1c2932");
    const char* foreground = light ? "#142631" : "#f4fafc";
    const char* accent = light ? "#006d62" : "#58e0c4";
    const char* warning = light ? "#8b2700" : "#ffd078";
    std::ostringstream svg;
    svg.imbue(std::locale::classic());
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"466\" height=\"466\""
           " viewBox=\"0 0 466 466\" role=\"img\" aria-labelledby=\"title\">"
           "<title id=\"title\">Limited Underground Display host preview</title>"
           "<defs><clipPath id=\"round\"><circle cx=\"233\" cy=\"233\" r=\"233\"/>"
           "</clipPath></defs><g clip-path=\"url(#round)\">"
           "<rect width=\"466\" height=\"466\" fill=\"" << background << "\"/>";
    // This is a reference status label, not a physical-link or alarm claim.
    const bool all_current = std::all_of(frame.widgets.begin(),
        frame.widgets.begin() + frame.widget_count,
        [](const auto& widget) { return widget.state == GaugeValueState::valid; });
    // Only the three-widget geometry has these known free regions. Other
    // capacities retain their exact plan boxes without overlapping chrome.
    if (frame.widget_count == 3) {
        text(svg, 233, 181, 10, "LIMITED UNDERGROUND", 210, foreground);
        text(svg, 233, 199, 15, "DISPLAY", 210, accent);
        text(svg, 233, 361, 11, all_current ? "DATA CURRENT" : "! CHECK DATA", 210,
             all_current ? accent : warning);
        text(svg, 233, 389, 9, "HOST REPLAY", 180, foreground);
    }
    for (std::size_t i = 0; i < plan.primitive_count; ++i) {
        const auto& primitive = plan.primitives[i];
        const auto& box = primitive.bounds;
        const double cx = box.x + box.width / 2.0;
        const double cy = box.y + box.height / 2.0;
        const auto color = primitive.attention_required ? warning : foreground;
        switch (primitive.kind) {
            case GaugeRoundRenderPrimitiveKind::widget_panel:
                svg << "<rect x=\"" << box.x << "\" y=\"" << box.y
                    << "\" width=\"" << box.width << "\" height=\"" << box.height
                    << "\" rx=\"9\" fill=\"" << panel << "\" stroke=\""
                    << (primitive.attention_required ? warning : accent) << "\"/>";
                break;
            case GaugeRoundRenderPrimitiveKind::label:
                text(svg, cx, cy, 11, std::string(primitive.label.bytes.data(),
                     primitive.label.length), box.width, foreground);
                break;
            case GaugeRoundRenderPrimitiveKind::state_badge:
                text(svg, cx, cy - 6, 13, "! " + std::string(state_name(primitive.state)),
                     box.width, color);
                text(svg, cx, cy + 12, 9, "NO CURRENT VALUE", box.width, color);
                break;
            case GaugeRoundRenderPrimitiveKind::numeric_value:
            case GaugeRoundRenderPrimitiveKind::needle:
            case GaugeRoundRenderPrimitiveKind::bar: {
                const std::string value = format_milli(primitive.value.raw_value);
                const auto* unit = unit_name(primitive.unit);
                if (unit == nullptr) return false;
                const bool numeric = primitive.kind == GaugeRoundRenderPrimitiveKind::numeric_value;
                text(svg, cx, cy - (numeric ? 4 : 8), numeric ? 25 : 18,
                     value, box.width, foreground);
                text(svg, cx, cy + (numeric ? 17 : 8), 10, unit, box.width, foreground);
                const double fraction = primitive.normalized_position / 1000000.0;
                if (primitive.kind == GaugeRoundRenderPrimitiveKind::bar) {
                    svg << "<rect x=\"" << box.x << "\" y=\"" << box.y + box.height - 6
                        << "\" width=\"" << box.width << "\" height=\"4\" fill=\"#65727a\"/>"
                        << "<rect x=\"" << box.x << "\" y=\"" << box.y + box.height - 6
                        << "\" width=\"" << box.width * fraction
                        << "\" height=\"4\" fill=\"" << accent << "\"/>";
                } else if (primitive.kind == GaugeRoundRenderPrimitiveKind::needle) {
                    const double center_y = box.y + box.height - 3;
                    const double angle = 3.141592653589793 * (1.0 - fraction);
                    const double radius = std::min(box.width / 3.0, 16.0);
                    svg << "<line x1=\"" << cx << "\" y1=\"" << center_y
                        << "\" x2=\"" << cx + radius * std::cos(angle)
                        << "\" y2=\"" << center_y - radius * std::sin(angle)
                        << "\" stroke=\"" << accent << "\" stroke-width=\"3\"/>";
                }
                break;
            }
            case GaugeRoundRenderPrimitiveKind::recovery_badge:
                text(svg, cx, cy, 10, "! CHECK SETTINGS", box.width, warning);
                break;
            case GaugeRoundRenderPrimitiveKind::status_indicator:
                return false;
        }
    }
    svg << "</g></svg>";
    output = svg.str();
    return true;
}

GaugeRendererError SvgRenderer::start() {
    if (running_) return GaugeRendererError::invalid_state;
    stop();
    running_ = true;
    return GaugeRendererError::none;
}
void SvgRenderer::stop() {
    running_ = pending_ = has_time_ = false;
    last_time_ = 0;
    queued_.clear();
    front_.clear();
}
GaugeRendererOfferResult SvgRenderer::offer(const GaugeDashboardFrame& frame) {
    if (!running_) return {GaugeRendererError::invalid_state};
    if (pending_) return {GaugeRendererError::busy};
    std::string candidate;
    if (!render_round_svg(frame, candidate)) return {GaugeRendererError::invalid_frame};
    queued_ = std::move(candidate);
    pending_ = true;
    return {GaugeRendererError::none};
}
GaugeRendererServiceResult SvgRenderer::service(std::uint64_t now_ms) {
    if (!running_) return {GaugeRendererError::invalid_state, false};
    if (has_time_ && now_ms < last_time_) return {GaugeRendererError::clock_regression, false};
    has_time_ = true;
    last_time_ = now_ms;
    if (!pending_) return {GaugeRendererError::none, false};
    front_.swap(queued_);
    queued_.clear();
    pending_ = false;
    return {GaugeRendererError::none, true};
}
}  // namespace opengauge::host_preview
