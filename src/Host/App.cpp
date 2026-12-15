#include "App.h"
#include "../Abi/AbiSmokeTests.h"

#include <windows.h>

using namespace winrt;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::UI::Core;

namespace hn::host
{
    IFrameworkView App::CreateView()
    {
        return *this;
    }

    void App::Initialize(CoreApplicationView const&)
    {
    }

    void App::SetWindow(CoreWindow const& window)
    {
        m_window = window;
        m_window.Closed([](CoreWindow const&, CoreWindowEventArgs const& args)
        {
            args.Handled(false);
        });
    }

    void App::Load(hstring const&)
    {
    }

    void App::Run()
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

    void App::Uninitialize()
    {
        m_window = nullptr;
    }
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    init_apartment(apartment_type::single_threaded);
    CoreApplication::Run(make<hn::host::App>());
    return 0;
}
