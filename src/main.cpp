#include <cstdio>
#include <memory>
#include <string>
#include <span>
#include <unordered_map>

#include <malbox/plugin.hpp>
#include "malbox_runtime_config.hpp"

class MyPlugin final : public malbox::Plugin {
public:
    void on_start(const std::unordered_map<std::string, std::string>& config) override {
        std::printf("[my-malbox-plugin] started with %zu config entries\n", config.size());
    }

    void on_task(const malbox::Task& task, const malbox::Context& ctx) override {
        int32_t task_id = task.id();

        ctx.emit_progress(0.5, "processing");

        std::string json = R"({"message": "hello from my plugin", "task_id": )"
                         + std::to_string(task_id) + "}";

        auto data = std::span<const uint8_t>{
            reinterpret_cast<const uint8_t*>(json.data()),
            json.size()
        };

        ctx.push_result(malbox::PluginResult::json("output", data));
    }

    void on_stop() override {
        std::printf("[my-malbox-plugin] stopped\n");
    }
};

int main() {
    malbox::PluginMeta meta{};
    meta.name        = "my-malbox-plugin";
    meta.version     = "0.1.0";
    meta.description = "A malbox plugin";
    meta.authors     = "Your Name";
    meta.plugin_type = malbox::PluginType::Guest;
    meta.state       = malbox::PluginState::Ephemeral;
    meta.execution   = malbox::ExecutionContext::Exclusive;

    malbox::run_guest_plugin(
        std::make_unique<MyPlugin>(),
        meta,
        malbox::generated::runtime_config);
    return 0;
}
