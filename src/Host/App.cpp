#include "../Abi/AbiSmokeTests.h"

#include <coroutine>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.UI.Core.h>

#include <windows.h>

using namespace winrt;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::UI::Core;

namespace
{
    // C++/WinRT derives its heap implementation from this type, so it must
    // not be declared final.
    struct App : winrt::implements<App, IFrameworkViewSource, IFrameworkView>
    {
        IFrameworkView CreateView()
        {
            return *this;
        }

        void Initialize(CoreApplicationView const&)
        {
        }

        void SetWindow(CoreWindow const& window)
        {
            m_window = window;
            m_window.Closed([](CoreWindow const&, CoreWindowEventArgs const& args)
            {
                args.Handled(false);
            });
        }

        void Load(hstring const&)
        {
        }

        void Run()
        {
            const HRESULT abiResult = hn::abi::RunAbiSmokeTests();
            if (FAILED(abiResult))
            {
                OutputDebugStringW(L"[HelloNeighborUWPXbox] Windows ABI smoke test failed.\n");
            }
            else
            {
                OutputDebugStringW(L"[HelloNeighborUWPXbox] Windows ABI smoke test passed.\n");
            }

            if (m_window)
            {
                m_window.Dispatcher().ProcessEvents(CoreProcessEventsOption::ProcessUntilQuit);
            }
        }

        void Uninitialize()
        {
            m_window = nullptr;
        }

    private:
        CoreWindow m_window{ nullptr };
    };
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    init_apartment(apartment_type::single_threaded);
    CoreApplication::Run(make<App>());
    return 0;
}
