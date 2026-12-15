#pragma once

#include <windows.h>
#include <roapi.h>
#include <windows.applicationmodel.core.h>
#include <windows.ui.core.h>
#include <wrl.h>
#include <wrl/implements.h>

namespace hn::host
{
    // Native WinRT ABI host: CoreWindow only, without C++/WinRT or XAML.
    class App final : public Microsoft::WRL::RuntimeClass<
        Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRt>,
        ABI::Windows::ApplicationModel::Core::IFrameworkViewSource,
        ABI::Windows::ApplicationModel::Core::IFrameworkView>
    {
        InspectableClass(L"HelloNeighborUWPXbox.App", BaseTrust);

    public:
        HRESULT STDMETHODCALLTYPE CreateView(
            ABI::Windows::ApplicationModel::Core::IFrameworkView** view) override;

        HRESULT STDMETHODCALLTYPE Initialize(
            ABI::Windows::ApplicationModel::Core::ICoreApplicationView* applicationView) override;

        HRESULT STDMETHODCALLTYPE SetWindow(
            ABI::Windows::UI::Core::ICoreWindow* window) override;

        HRESULT STDMETHODCALLTYPE Load(HSTRING entryPoint) override;

        HRESULT STDMETHODCALLTYPE Run() override;

        HRESULT STDMETHODCALLTYPE Uninitialize() override;

    private:
        Microsoft::WRL::ComPtr<ABI::Windows::UI::Core::ICoreWindow> m_window;
    };
}
