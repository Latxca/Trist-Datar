#include "pch.h"
#include "MainPage.xaml.h"

using namespace TristDatar;
using namespace Platform;
using namespace concurrency;
using namespace Windows::Foundation;
using namespace Windows::System::UserProfile;
using namespace Windows::UI::Xaml;
using namespace Windows::UI::Xaml::Navigation;

MainPage::MainPage() : progress(0) {
    InitializeComponent();
    timer = ref new DispatcherTimer();
    timer->Interval = TimeSpan{ 1200000 };
    timer->Tick += ref new EventHandler<Object^>(this, &MainPage::OnTick);

    create_task(UserInformation::GetPrincipalNameAsync()).then([this](String^ name) {
        if (name != nullptr && name->Length() > 0) {
            UserStatus->Text = ref new String((std::wstring(L"Current account: ") + name->Data()).c_str());
        } else {
            UserStatus->Text = L"Current account: unavailable to this UWP identity context";
        }
    });
}

void MainPage::RunSimulation_Click(Object^, RoutedEventArgs^) {
    progress = 0;
    SimulationProgress->Value = 0;
    Status->Text = L"Simulating zero-fill verification in memory…";
    timer->Start();
}

void MainPage::OnTick(Object^, Object^) {
    progress += 10;
    if (progress > 100) progress = 100;
    SimulationProgress->Value = progress;
    if (progress == 100) {
        timer->Stop();
        Status->Text = L"Simulation complete — no filesystem access was performed.";
    }
}
