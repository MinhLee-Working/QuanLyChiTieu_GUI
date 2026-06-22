#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    QuanLyChiTieu_GUI::MainForm^ form = gcnew QuanLyChiTieu_GUI::MainForm();
    Application::Run(form);

    return 0;
}