#pragma once

#include <winerror.h>

namespace hn::abi
{
    // Returns S_OK when the SDK-provided HSTRING ABI smoke test passes.
    // This validates basic ABI usage; it does not prove full game compatibility.
    HRESULT RunAbiSmokeTests() noexcept;
}
