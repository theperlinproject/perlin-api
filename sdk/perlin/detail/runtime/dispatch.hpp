#pragma once

namespace perlin {
    inline std::vector<std::string> Context::split(const std::string& text) {
        std::vector<std::string> out;
        size_t at = 0;
        while (at < text.size()) {
            while (at < text.size() && text[at] == ' ')
                at++;
            if (at >= text.size())
                break;
            std::string token;
            if (text[at] == '"') {
                at++;
                while (at < text.size() && text[at] != '"')
                    token += text[at++];
                at++;
            } else {
                while (at < text.size() && text[at] != ' ')
                    token += text[at++];
            }
            out.push_back(std::move(token));
        }
        return out;
    }

    inline void Context::run_timers() {
        for (size_t i = 0; i < timers.size(); i++) {
            Timer& t = timers[i];
            if (!t.alive || t.due > elapsed)
                continue;
            auto fn = t.fn;
            if (t.period > 0)
                t.due += t.period;
            else
                t.alive = false;
            fn();
        }
        std::erase_if(timers, [](const Timer& t) { return !t.alive; });
    }

    inline void Context::draw_layers(const abi::EventFrame& frame) {
        for (Layer& layer : layers) {
            ui::Canvas canvas(frame.guiWidth, frame.guiHeight);
            layer.draw(canvas);
            const auto& data = canvas.commands().data;
            if (data == layer.last)
                continue;
            layer.last = data;
            if (data.empty())
                (void)ui::clear(layer.name);
            else
                (void)ui::submit(layer.name, layer.z, canvas);
        }
    }

    inline void Context::dispatch(abi::Event id, abi::Reader& r, uint32_t& flags) {
        switch (id) {
        case abi::Event::Tick: {
            abi::Reader copy = r;
            const auto t = copy.read<abi::payload_t<abi::Event::Tick>>();
            ticks = t.tick;
            elapsed += t.dt;
            run_timers();
            break;
        }
        case abi::Event::Frame: {
            abi::Reader copy = r;
            draw_layers(copy.read<abi::payload_t<abi::Event::Frame>>());
            break;
        }
        case abi::Event::Command: {
            abi::Reader copy = r;
            const auto c = copy.read<abi::payload_t<abi::Event::Command>>();
            if (const auto it = commands.find(c.name); it != commands.end()) {
                CommandCall call{c.name, c.args, split(c.args)};
                it->second(call);
                flags |= abi::kEventCancel;
            }
            break;
        }
        case abi::Event::Key: {
            abi::Reader copy = r;
            const auto k = copy.read<abi::payload_t<abi::Event::Key>>();
            if (const auto it = keys.find(k.id); it != keys.end())
                it->second(k.down);
            break;
        }
        case abi::Event::SettingChanged: {
            abi::Reader copy = r;
            const auto e = copy.read<abi::payload_t<abi::Event::SettingChanged>>();
            if (e.kind == abi::SettingKind::Button) {
                if (const auto it = press_handlers.find(e.id); it != press_handlers.end())
                    it->second();
            } else {
                detail_settings::store().put(e.id, e.value);
                if (const auto it = change_handlers.find(e.id); it != change_handlers.end())
                    for (auto& fn : it->second)
                        fn(e.value);
            }
            for (auto& observer : setting_observers)
                observer(e);
            break;
        }
        case abi::Event::HttpResponse: {
            abi::Reader copy = r;
            const auto e = copy.read<abi::payload_t<abi::Event::HttpResponse>>();
            auto& pending = net::detail_net::pending();
            if (const auto it = pending.find(e.id); it != pending.end()) {
                net::Response response;
                response.status = e.status;
                response.error = e.error;
                for (const auto& h : e.headers)
                    response.headers.push_back({h.first, h.second});
                response.body = e.body;
                auto cb = std::move(it->second);
                pending.erase(it);
                if (cb)
                    cb(response);
            }
            break;
        }
        default:
            break;
        }
        const auto it = handlers.find(static_cast<uint32_t>(id));
        if (it == handlers.end())
            return;
        for (Handler& h : it->second) {
            abi::Reader copy = r;
            if (h(copy) == Flow::cancel)
                flags |= abi::kEventCancel;
        }
    }

    inline void Context::run_unload() {
        for (auto& fn : unload_handlers)
            fn();
        if (cfg && cfg->changed())
            (void)cfg->save();
    }
}
