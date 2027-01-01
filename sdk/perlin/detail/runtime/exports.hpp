#pragma once

void perlin_plugin_main(perlin::Context& ctx);

extern "C" {
__attribute__((export_name("perlin_alloc"))) inline void* perlin_alloc(uint32_t size) {
    return ::operator new(size ? size : 1);
}
__attribute__((export_name("perlin_free"))) inline void perlin_free(void* p) {
    ::operator delete(p);
}

__attribute__((export_name("perlin_api_revision"))) inline uint32_t perlin_api_revision() {
    return perlin::abi::kApiRevision;
}
__attribute__((export_name("perlin_subscriptions"))) inline uint32_t perlin_subscriptions() {
    return perlin::detail::context().subscriptions()[0];
}
__attribute__((export_name("perlin_subscriptions_hi"))) inline uint32_t perlin_subscriptions_hi() {
    return perlin::abi::kSubscriptionWords > 1 ? perlin::detail::context().subscriptions()[1] : 0u;
}
__attribute__((export_name("perlin_subscriptions_word"))) inline uint32_t perlin_subscriptions_word(uint32_t word) {
    const auto mask = perlin::detail::context().subscriptions();
    return word < mask.size() ? mask[word] : 0u;
}
__attribute__((export_name("perlin_event"))) inline uint32_t perlin_event(uint32_t id, const uint8_t* data,
                                                                          uint32_t len) {
    perlin::Context& ctx = perlin::detail::context();
    perlin::abi::Reader r(data, len);
    uint32_t flags = 0;
    const auto event = static_cast<perlin::abi::Event>(id);
    if (event == perlin::abi::Event::Load) {
        perlin_plugin_main(ctx);
        return 0;
    }
    if (event == perlin::abi::Event::Unload) {
        ctx.dispatch(event, r, flags);
        ctx.run_unload();
        return 0;
    }
    ctx.dispatch(event, r, flags);
    return flags;
}
}
