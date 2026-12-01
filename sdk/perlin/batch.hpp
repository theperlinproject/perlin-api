#pragma once
#include "perlin/rpc.hpp"
#include <span>

namespace perlin::batch {
    template <Op O> abi::HostBatchCall request() {
        static_assert(std::is_same_v<typename abi::OpSpec<O>::Request, abi::Nothing>);
        return {static_cast<uint32_t>(O), {}};
    }
    template <Op O> abi::HostBatchCall request(const typename abi::OpSpec<O>::Request& value) {
        static_assert(!std::is_same_v<typename abi::OpSpec<O>::Request, abi::Nothing> &&
                      !std::is_same_v<typename abi::OpSpec<O>::Request, abi::Raw>);
        abi::Writer w; w.write(value);
        return {static_cast<uint32_t>(O), std::move(w.data)};
    }
    template <Op O> Result<detail::call_result_t<typename abi::OpSpec<O>::Response>> decode(const abi::HostBatchResult& entry) {
        using Res = typename abi::OpSpec<O>::Response;
        if (entry.status != Status::Ok) return unexpected(Error{entry.status});
        if constexpr (std::is_same_v<Res, abi::Nothing>) {
            if (!entry.response.empty()) return unexpected(Error{Status::Failed});
            return {};
        } else if constexpr (std::is_same_v<Res, abi::Raw>) {
            return entry.response;
        } else {
            abi::Reader r(entry.response.data(), entry.response.size());
            auto value = r.read<Res>();
            if (!r.Ok() || r.Remaining()) return unexpected(Error{Status::Failed});
            return value;
        }
    }
    inline Result<abi::BatchReadResponse> read(std::vector<abi::HostBatchCall> calls) {
        return perlin::call<Op::BatchRead>(abi::BatchReadRequest{std::move(calls)});
    }
    inline Result<abi::BatchApplyResponse> apply(std::vector<abi::HostBatchCall> calls) {
        return perlin::call<Op::BatchApply>(abi::BatchApplyRequest{std::move(calls)});
    }
    inline Result<abi::BatchSupportedResponse> supported() { return perlin::call<Op::BatchSupported>(); }
}
