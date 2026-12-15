#include "AbiSmokeTests.h"

#include <windows.h>
#include <winstring.h>

#include <cwchar>

namespace hn::abi
{
    HRESULT RunAbiSmokeTests() noexcept
    {
        static constexpr wchar_t expected[] = L"HelloNeighborUWPXbox";
        HSTRING value = nullptr;

        HRESULT hr = WindowsCreateString(
            expected,
            static_cast<UINT32>((sizeof(expected) / sizeof(expected[0])) - 1),
            &value);

        if (FAILED(hr))
        {
            return hr;
        }

        UINT32 length = 0;
        const wchar_t* actual = WindowsGetStringRawBuffer(value, &length);

        const bool matches =
            actual != nullptr &&
            length == (sizeof(expected) / sizeof(expected[0])) - 1 &&
            std::wmemcmp(actual, expected, length) == 0;

        const HRESULT deleteResult = WindowsDeleteString(value);

        if (!matches)
        {
            return E_FAIL;
        }

        return deleteResult;
    }
}
