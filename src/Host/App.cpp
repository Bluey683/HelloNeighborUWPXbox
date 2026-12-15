#include "../Abi/AbiSmokeTests.h"

#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.Foundation.h>

#include <windows.h>

using namespace winrt;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::UI::Core;

namespace
{
    struct App final : winrt::implements<App, IFrameworkViewSource, IFrameworkView>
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
            // The ABI check is intentionally small and runs before the event loop.
            // A failure is sent to the debugger; the host remains available for
            // platform diagnostics rather than pretending the game has launched.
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
