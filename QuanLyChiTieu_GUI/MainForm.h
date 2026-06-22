#pragma once
#include "GiaoDichControl.h"
#include "Utils.h"
#include "BaoCaoControl.h"

namespace QuanLyChiTieu_GUI {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class MainForm : public Form
    {
    private:
        Label^ lblTitle;
        Label^ lblTongThu;
        Label^ lblTongChi;
        Label^ lblSoDu;
        TabControl^ tabMain;
        GiaoDichControl^ giaoDichCtrl;

        Label^ TaoTheTongKet(String^ text, int x, int y, Color mauNen)
        {
            Label^ lbl = gcnew Label();
            lbl->Text = text;
            lbl->Location = Point(x, y);
            lbl->Size = Drawing::Size(240, 70);
            lbl->BackColor = mauNen;
            lbl->Font = gcnew Drawing::Font(L"Segoe UI", 13, FontStyle::Bold);
            lbl->TextAlign = ContentAlignment::MiddleCenter;
            return lbl;
        }

        void CapNhatTongKet()
        {
            double tongThu = giaoDichCtrl->TongThu;
            double tongChi = giaoDichCtrl->TongChi;
            double soDu = tongThu - tongChi;
            lblTongThu->Text = L"Tổng thu\n" + Utils::DinhDangTienHienThi(tongThu);
            lblTongChi->Text = L"Tổng chi\n" + Utils::DinhDangTienHienThi(tongChi);
            lblSoDu->Text = L"Số dư\n" + Utils::DinhDangTienHienThi(soDu);
        }

        void giaoDich_DataChanged(Object^ sender, EventArgs^ e)
        {
            CapNhatTongKet();
        }

        void MainForm_Resize(Object^ sender, EventArgs^ e)
        {
            if (this->WindowState != FormWindowState::Minimized)
            {
                if (giaoDichCtrl != nullptr)
                    giaoDichCtrl->Refresh();
                this->Refresh();
            }
        }

        void InitializeComponent()
        {
            this->Text = L"Quản lý chi tiêu cá nhân";
            this->Size = Drawing::Size(1100, 720);
            this->MinimumSize = Drawing::Size(1100, 720);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
            this->BackColor = Color::White;
            this->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Regular);
            this->Resize += gcnew EventHandler(this, &MainForm::MainForm_Resize);

            // Title
            lblTitle = gcnew Label();
            lblTitle->Text = L"QUẢN LÝ CHI TIÊU CÁ NHÂN";
            lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 22, FontStyle::Bold);
            lblTitle->ForeColor = Color::FromArgb(0, 128, 96);
            lblTitle->AutoSize = true;
            lblTitle->Location = Point(30, 20);
            this->Controls->Add(lblTitle);

            // Summary cards
            lblTongThu = TaoTheTongKet(L"Tổng thu\n0 VND", 30, 80, Color::FromArgb(230, 255, 240));
            lblTongChi = TaoTheTongKet(L"Tổng chi\n0 VND", 300, 80, Color::FromArgb(255, 235, 235));
            lblSoDu = TaoTheTongKet(L"Số dư\n0 VND", 570, 80, Color::FromArgb(235, 245, 255));
            this->Controls->Add(lblTongThu);
            this->Controls->Add(lblTongChi);
            this->Controls->Add(lblSoDu);

            // TabControl
            tabMain = gcnew TabControl();
            tabMain->Location = Point(30, 170);
            tabMain->Size = Drawing::Size(1020, 480);
            tabMain->Anchor = AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
            this->Controls->Add(tabMain);

            // Tạo các tab page cần dùng
            TabPage^ tabGiaoDich = gcnew TabPage(L"Giao dịch");
            TabPage^ tabBaoCao = gcnew TabPage(L"Báo cáo");

            tabMain->TabPages->Add(tabGiaoDich);
            tabMain->TabPages->Add(tabBaoCao);

            // Thêm GiaoDichControl
            giaoDichCtrl = gcnew GiaoDichControl();
            giaoDichCtrl->Dock = DockStyle::Fill;
            giaoDichCtrl->DataChanged += gcnew EventHandler(this, &MainForm::giaoDich_DataChanged);
            tabGiaoDich->Controls->Add(giaoDichCtrl);

            // Tab Báo cáo
            BaoCaoControl^ baoCaoCtrl = gcnew BaoCaoControl();
            baoCaoCtrl->Dock = DockStyle::Fill;
            tabBaoCao->Controls->Add(baoCaoCtrl);

            // Cập nhật tổng kết lần đầu
            CapNhatTongKet();
        }

    public:
        MainForm()
        {
            InitializeComponent();
        }
    };
}