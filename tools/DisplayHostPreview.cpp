#include <filesystem>
#include <fstream>
#include <iostream>
#include "host-preview/preview_scenarios.hpp"

namespace {
std::string js_string(const std::string& input) {
    std::string out = "\"";
    for (const char ch : input) {
        switch (ch) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '<': out += "\\u003c"; break;
            case '>': out += "\\u003e"; break;
            case '&': out += "\\u0026"; break;
            default: out += ch; break;
        }
    }
    return out + '"';
}
void write_file(const std::filesystem::path& file, const std::string& content) {
    // Generated evidence must not silently replace an earlier run.
    if (std::filesystem::exists(file)) throw std::runtime_error("Output already exists: " + file.string());
    std::ofstream output(file, std::ios::binary);
    output << content;
    output.close();
    if (!output) throw std::runtime_error("Cannot write: " + file.string());
}
}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("Usage: display_host_preview <new-output-directory>");
        const std::filesystem::path directory{argv[1]};
        if (std::filesystem::exists(directory)) throw std::runtime_error("Use a new output directory.");
        std::filesystem::create_directories(directory);
        const auto snapshots = opengauge::host_preview::run_scenarios();
        std::string data = "[";
        for (std::size_t i = 0; i < snapshots.size(); ++i) {
            const auto& snapshot = snapshots[i];
            write_file(directory / (std::to_string(i) + ".svg"), snapshot.svg);
            if (i != 0) data += ',';
            data += "{title:" + js_string(snapshot.title) + ",note:" + js_string(snapshot.note) +
                ",time:" + std::to_string(snapshot.time_ms) + ",svg:" + js_string(snapshot.svg) + "}";
        }
        data += ']';
        const std::string html = R"HTML(<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1"><title>Display host preview</title>
<style>*{box-sizing:border-box}body{margin:0;background:#0b1217;color:#eef7fa;font:16px system-ui,sans-serif}
main{max-width:1080px;margin:auto;padding:40px 24px}header small{color:#62d9c0;letter-spacing:.16em;font-weight:700}
h1{font-size:36px;line-height:1.15;margin:14px 0}header p{color:#b6c7d0;max-width:760px;line-height:1.6}
.grid{display:grid;grid-template-columns:minmax(0,466px) 1fr;gap:48px;align-items:center;margin-top:32px}
#screen{aspect-ratio:1}svg{width:100%;height:auto;display:block;border-radius:50%;box-shadow:0 12px 60px #0008}
aside{padding:24px;background:#16232c;border-radius:16px}h2{font-size:25px;margin:0 0 16px}
#note{color:#c7d5dc;line-height:1.65;min-height:120px}.meta{color:#63dfc3;font:13px ui-monospace,monospace}
input{width:100%;accent-color:#63dfc3;margin:24px 0}button{padding:12px 16px;border:1px solid #526672;
border-radius:8px;background:#233640;color:#fff;cursor:pointer;font:inherit}button:disabled{opacity:.4;cursor:default}
button:focus-visible,input:focus-visible{outline:3px solid #f7cc72;outline-offset:3px}.buttons{display:flex;gap:8px;flex-wrap:wrap}
footer{margin-top:36px;color:#a9bac3;font-size:13px;line-height:1.7}a{color:#7ce7d0}
@media(max-width:760px){.grid{grid-template-columns:1fr;gap:28px}#screen{max-width:466px;width:100%;margin:auto}main{padding:24px 16px}}
</style><main><header><small>LIMITED UNDERGROUND / ENGINEERING PREVIEW</small><h1>Display</h1>
<p>Round-gauge replay from the actual C++ telemetry and rendering pipeline. Step through startup, invalid input, connection loss and recovery. All measurements are synthetic.</p></header>
<section class="grid"><div id="screen"></div><aside><p class="meta" id="meta"></p><h2 id="title"></h2><p id="note"></p>
<label for="step">State transition</label><input id="step" type="range" min="0" value="0" step="1">
<div class="buttons"><button id="previous">Previous</button><button id="play">Play replay</button><button id="next">Next</button></div>
<p class="meta" id="playback" aria-live="polite">Replay paused</p></aside></section>
<footer>Host preview only. No live device, radio, physical brightness, touch, power or hardware acceptance is implied.
Three widgets use the existing 466 × 466 round render-plan geometry. The 1000 ms stale deadline is a demonstration setting.
Settings recovery and data quality are visible independently. This preview does not implement vehicle alarm priorities.</footer></main>
<script>const frames=)HTML" + data + R"HTML(;
const byId=id=>document.getElementById(id);let timer=null;const step=byId('step');step.max=frames.length-1;
function pause(){clearInterval(timer);timer=null;byId('play').textContent='Play replay';byId('playback').textContent='Replay paused';}
function show(){const i=Number(step.value),f=frames[i];byId('screen').innerHTML=f.svg;byId('title').textContent=f.title;
byId('note').textContent=f.note;byId('meta').textContent=`HOST REPLAY · ${i+1}/${frames.length} · t=${f.time} ms`;
byId('previous').disabled=i===0;byId('next').disabled=i===frames.length-1;}
step.oninput=()=>{pause();show()};byId('previous').onclick=()=>{pause();step.value=Number(step.value)-1;show()};
byId('next').onclick=()=>{pause();step.value=Number(step.value)+1;show()};byId('play').onclick=()=>{if(timer){pause();return;}
if(Number(step.value)===frames.length-1)step.value=0;show();byId('play').textContent='Pause replay';
byId('playback').textContent='Replay running · one captured transition every 2 seconds';timer=setInterval(()=>{
if(Number(step.value)===frames.length-1){pause();return;}step.value=Number(step.value)+1;show();},2000)};
document.addEventListener('visibilitychange',()=>{if(document.hidden)pause()});show();</script></html>)HTML";
        write_file(directory / "index.html", html);
        std::cout << snapshots.size() << " real-pipeline replay frames written to " << directory.string() << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
