#pragma once

// Make the standard C++20 coroutine library visible before C++/WinRT
// performs its coroutine feature detection in winrt/base.h.
#include <coroutine>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.UI.Core.h>

namespace hn::host
{
    // CoreWindow-based UWP application host. No XAML dependency.
    struct App : winrt::implements<
        App,
        winrt::Windows::ApplicationModel::Core::IFrameworkViewSource,
        winrt::Windows::ApplicationModel::Core::IFrameworkView>
    {
        winrt::Windows::ApplicationModel::Core::IFrameworkView CreateView();

        void Initialize(
            winrt::Windows::ApplicationModel::Core::CoreApplicationView const& view);

        void SetWindow(winrt::Windows::UI::Core::CoreWindow const& window);

        void Load(winrt::hstring const& entryPoint);

        void Run();

        void Uninitialize();

    private:
        winrt::Windows::UI::Core::CoreWindow m_window{ nullptr };
    };
}
