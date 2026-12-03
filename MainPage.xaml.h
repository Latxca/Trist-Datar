#pragma once
#include "MainPage.g.h"

namespace TristDatar {
    public ref class MainPage sealed {
    public:
        MainPage();
    private:
        void RunSimulation_Click(Platform::Object^ sender, Windows::UI::Xaml::RoutedEventArgs^ e);
        void OnTick(Platform::Object^ sender, Platform::Object^ e);
        Windows::UI::Xaml::DispatcherTimer^ timer;
        int progress;
    };
}
