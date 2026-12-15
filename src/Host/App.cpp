#include "App.h"
#include "../Abi/AbiSmokeTests.h"

#include <windows.h>
#include <roapi.h>
#include <winstring.h>

using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Make;
using ABI::Windows::ApplicationModel::Core::ICoreApplicationStatics;
using ABI::Windows::ApplicationModel::Core::IFrameworkView;

namespace hn::host
{
    HRESULT STDMETHODCALLTYPE App::CreateView(IFrameworkView** view)
    {
        if (view == nullptr)
        {
            return E_POINTER;
        }

        *view = nullptr;
        return Make<App>().CopyTo(view);
    }

    HRESULT STDMETHODCALLTYPE App::Initialize(
        ABI::Windows::ApplicationModel::Core::ICoreApplicationView*)
    {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE App::SetWindow(
        ABI::Windows::UI::Core::ICoreWindow* window)
    {
        if (window == nullptr)
        {
            return E_POINTER;
        }

        m_window = window;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE App::Load(HSTRING)
    {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE App::Run()
    {
        const HRESULT abiResult = hn::abi::RunAbiSmokeTests();
        OutputDebugStringW(FAILED(abiResult)
            ? L"[HelloNeighborUWPXbox] Windows ABI smoke test failed.\n"
            : L"[HelloNeighborUWPXbox] Windows ABI smoke test passed.\n");

        if (!m_window)
        {
            return S_OK;
        }

        ComPtr<ABI::Windows::UI::Core::ICoreDispatcher> dispatcher;
        HRESULT hr = m_window->get_Dispatcher(&dispatcher);
        if (FAILED(hr))
        {
            return hr;
        }

        return dispatcher->ProcessEvents(
            ABI::Windows::UI::Core::CoreProcessEventsOption_ProcessUntilQuit);
    }

    HRESULT STDMETHODCALLTYPE App::Uninitialize()
    {
        m_window.Reset();
        return S_OK;
    }
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    HRESULT hr = RoInitialize(RO_INIT_SINGLETHREADED);
    if (FAILED(hr))
    {
        return static_cast<int>(hr);
    }

    HSTRING className = nullptr;
    hr = WindowsCreateString(
        L"Windows.ApplicationModel.Core.CoreApplication",
        static_cast<UINT32>(sizeof(L"Windows.ApplicationModel.Core.CoreApplication") / sizeof(wchar_t) - 1),
        &className);

    ComPtr<ICoreApplicationStatics> coreApplication;
    if (SUCCEEDED(hr))
    {
        hr = RoGetActivationFactory(
            className,
            IID_PPV_ARGS(&coreApplication));
    }

    if (className != nullptr)
    {
        WindowsDeleteString(className);
    }

    if (SUCCEEDED(hr))
    {
        ComPtr<ABI::Windows::ApplicationModel::Core::IFrameworkViewSource> source;
        hr = Make<hn::host::App>().As(&source);
        if (SUCCEEDED(hr))
        {
            hr = coreApplication->Run(source.Get());
        }
    }

    RoUninitialize();
    return FAILED(hr) ? static_cast<int>(hr) : 0;
}
