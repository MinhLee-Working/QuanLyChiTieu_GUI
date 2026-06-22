#pragma once
#include "Utils.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;
using namespace System::Text;
using namespace System::Globalization;
using namespace System::Collections::Generic;

public ref class BaoCaoControl : public UserControl
{
private:
    ComboBox^ cboThang;
    Button^ btnCapNhat;
    DataGridView^ dgvThongKe;
    Label^ lblTongThu;
    Label^ lblTongChi;
    Label^ lblChenhLech;
    Label^ lblSoGiaoDich;
    Label^ lblDebug;
    Label^ lblDanhMuc;

    String^ layDuongDanFileChiTieu()
    {
        String^ path1 = L"chitieu.csv";
        if (File::Exists(path1)) return path1;

        String^ path2 = Path::Combine(Application::StartupPath, L"chitieu.csv");
        if (File::Exists(path2)) return path2;

        String^ path3 = Path::GetFullPath(Path::Combine(Application::StartupPath, L"..\\..\\chitieu.csv"));
        if (File::Exists(path3)) return path3;

        return path2;
    }

    void HienThiBaoCaoRong()
    {
        lblTongThu->Text = L"Tổng thu: 0 VND";
        lblTongChi->Text = L"Tổng chi: 0 VND";
        lblChenhLech->Text = L"Chênh lệch: 0 VND";
        lblSoGiaoDich->Text = L"Số giao dịch: 0";

        dgvThongKe->Rows->Clear();
        dgvThongKe->Rows->Add(L"Chưa có dữ liệu", L"", L"", L"");

        lblDebug->Text = L"Chưa có file chitieu.csv";
        lblDanhMuc->Text = L"Danh mục: Không có";
    }

    void CapNhatBaoCao()
    {
        int thang = cboThang->SelectedIndex;
        if (thang < 0) return;

        // Đọc file CSV
        String^ path = layDuongDanFileChiTieu();
        if (!File::Exists(path))
        {
            HienThiBaoCaoRong();
            return;
        }

        List<array<Object^>^>^ transactions = gcnew List<array<Object^>^>();
        StreamReader^ reader = gcnew StreamReader(path, Encoding::UTF8);
        int dongDoc = 0;
        while (!reader->EndOfStream)
        {
            String^ line = reader->ReadLine();
            if (String::IsNullOrWhiteSpace(line)) continue;
            dongDoc++;
            if (line[0] == 0xFEFF) line = line->Substring(1);

            array<String^>^ parts = line->Split(',');
            if (parts->Length < 5) continue;

            String^ loai = parts[0]->Trim();
            if (loai->Equals(L"Loai", StringComparison::OrdinalIgnoreCase) ||
                loai->Equals(L"Loại", StringComparison::OrdinalIgnoreCase))
                continue;

            String^ danhMuc = parts[1]->Trim();
            double soTien = Utils::LaySoTienTuText(parts[2]->Trim());
            String^ ngayStr = parts[4]->Trim();

            DateTime ngay;
            if (!DateTime::TryParseExact(ngayStr, L"dd/MM/yyyy", CultureInfo::InvariantCulture, DateTimeStyles::None, ngay))
                if (!DateTime::TryParseExact(ngayStr, L"d/M/yyyy", CultureInfo::InvariantCulture, DateTimeStyles::None, ngay))
                    continue;

            int t = ngay.Month - 1;
            array<Object^>^ item = gcnew array<Object^>{ loai, danhMuc, soTien, t };
            transactions->Add(item);
        }
        reader->Close();

        // Lọc theo tháng
        List<array<Object^>^>^ giaoDichThang = gcnew List<array<Object^>^>();
        for each (auto item in transactions)
        {
            int t = safe_cast<int>(item[3]);
            if (t == thang)
                giaoDichThang->Add(item);
        }

        lblDebug->Text = L"Đã đọc: " + dongDoc + L" dòng, lọc được: " + giaoDichThang->Count + L" giao dịch";

        if (giaoDichThang->Count == 0)
        {
            lblTongThu->Text = L"Tổng thu: 0 VND";
            lblTongChi->Text = L"Tổng chi: 0 VND";
            lblChenhLech->Text = L"Chênh lệch: 0 VND";
            lblSoGiaoDich->Text = L"Số giao dịch: 0";
            dgvThongKe->Rows->Clear();
            dgvThongKe->Rows->Add(L"Không có dữ liệu", L"", L"", L"");
            lblDanhMuc->Text = L"Danh mục: Không có";
            dgvThongKe->Refresh();
            return;
        }

        // Nhóm theo danh mục
        Dictionary<String^, Tuple<double, double>^>^ thongKe = gcnew Dictionary<String^, Tuple<double, double>^>();

        for each (auto item in giaoDichThang)
        {
            String^ loai = safe_cast<String^>(item[0]);
            String^ danhMuc = safe_cast<String^>(item[1]);
            double tien = safe_cast<double>(item[2]);

            if (!thongKe->ContainsKey(danhMuc))
                thongKe->Add(danhMuc, Tuple::Create(0.0, 0.0));

            Tuple<double, double>^ current = thongKe[danhMuc];
            if (loai == L"Thu")
                thongKe[danhMuc] = Tuple::Create(current->Item1 + tien, current->Item2);
            else if (loai == L"Chi")
                thongKe[danhMuc] = Tuple::Create(current->Item1, current->Item2 + tien);
        }

        // Hiển thị danh sách danh mục để debug
        String^ dsDanhMuc = L"";
        for each (auto kvp in thongKe)
            dsDanhMuc += kvp.Key + L", ";
        lblDanhMuc->Text = L"Danh mục: " + dsDanhMuc;

        // Tính tổng
        double tongThu = 0, tongChi = 0;
        for each (auto kvp in thongKe)
        {
            tongThu += kvp.Value->Item1;
            tongChi += kvp.Value->Item2;
        }

        lblTongThu->Text = L"Tổng thu: " + Utils::DinhDangTienHienThi(tongThu);
        lblTongChi->Text = L"Tổng chi: " + Utils::DinhDangTienHienThi(tongChi);
        lblChenhLech->Text = L"Chênh lệch: " + Utils::DinhDangTienHienThi(tongThu - tongChi);
        lblSoGiaoDich->Text = L"Số giao dịch: " + giaoDichThang->Count;

        // ===== QUAN TRỌNG: Xóa và thêm lại dòng =====
        dgvThongKe->Rows->Clear();

        int soDongThem = 0;
        for each (auto kvp in thongKe)
        {
            double thu = kvp.Value->Item1;
            double chi = kvp.Value->Item2;
            double chenhLech = thu - chi;
            dgvThongKe->Rows->Add(
                kvp.Key,
                Utils::DinhDangTienHienThi(thu),
                Utils::DinhDangTienHienThi(chi),
                Utils::DinhDangTienHienThi(chenhLech)
            );
            soDongThem++;
        }

        // Thêm dòng tổng
        dgvThongKe->Rows->Add(
            L"TỔNG",
            Utils::DinhDangTienHienThi(tongThu),
            Utils::DinhDangTienHienThi(tongChi),
            Utils::DinhDangTienHienThi(tongThu - tongChi)
        );

        // Tô màu dòng tổng
        int rowCount = dgvThongKe->Rows->Count - 1;
        dgvThongKe->Rows[rowCount]->DefaultCellStyle->BackColor = Color::LightGray;
        dgvThongKe->Rows[rowCount]->DefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);

        // ===== FIX LAYOUT: Buộc hiển thị từ dòng đầu tiên =====
        if (dgvThongKe->Rows->Count > 0)
        {
            dgvThongKe->FirstDisplayedScrollingRowIndex = 0;
        }
        dgvThongKe->Refresh();

        // Thêm label debug số dòng trong DataGridView
        lblDebug->Text = lblDebug->Text + L" | DataGridView có " + dgvThongKe->Rows->Count + L" dòng";
    }

    void InitializeComponent()
    {
        this->Size = Drawing::Size(1020, 480);
        this->BackColor = Color::White;

        // Root layout: chia rõ 3 hàng để tránh DataGridView bị panel che mất.
        TableLayoutPanel^ rootLayout = gcnew TableLayoutPanel();
        rootLayout->Dock = DockStyle::Fill;
        rootLayout->ColumnCount = 1;
        rootLayout->RowCount = 3;
        rootLayout->Margin = System::Windows::Forms::Padding(0);
        rootLayout->Padding = System::Windows::Forms::Padding(0);
        rootLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 45)); // summary
        rootLayout->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 80)); // filter
        rootLayout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100)); // bảng

        // ================= PANEL SUMMARY =================
        Panel^ panelSummary = gcnew Panel();
        panelSummary->Dock = DockStyle::Fill;
        panelSummary->BackColor = Color::White;
        panelSummary->Margin = System::Windows::Forms::Padding(0);

        TableLayoutPanel^ summaryTable = gcnew TableLayoutPanel();
        summaryTable->Dock = DockStyle::Fill;
        summaryTable->ColumnCount = 4;
        summaryTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
        summaryTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
        summaryTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
        summaryTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
        summaryTable->RowCount = 1;
        summaryTable->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100));
        summaryTable->Margin = System::Windows::Forms::Padding(0);
        summaryTable->Padding = System::Windows::Forms::Padding(0);
        panelSummary->Controls->Add(summaryTable);

        lblTongThu = gcnew Label();
        lblTongThu->Text = L"Tổng thu: 0 VND";
        lblTongThu->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
        lblTongThu->ForeColor = Color::Green;
        lblTongThu->TextAlign = ContentAlignment::MiddleLeft;
        lblTongThu->AutoSize = false;
        lblTongThu->Dock = DockStyle::Fill;
        summaryTable->Controls->Add(lblTongThu, 0, 0);

        lblTongChi = gcnew Label();
        lblTongChi->Text = L"Tổng chi: 0 VND";
        lblTongChi->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
        lblTongChi->ForeColor = Color::Red;
        lblTongChi->TextAlign = ContentAlignment::MiddleLeft;
        lblTongChi->AutoSize = false;
        lblTongChi->Dock = DockStyle::Fill;
        summaryTable->Controls->Add(lblTongChi, 1, 0);

        lblChenhLech = gcnew Label();
        lblChenhLech->Text = L"Chênh lệch: 0 VND";
        lblChenhLech->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
        lblChenhLech->ForeColor = Color::Blue;
        lblChenhLech->TextAlign = ContentAlignment::MiddleLeft;
        lblChenhLech->AutoSize = false;
        lblChenhLech->Dock = DockStyle::Fill;
        summaryTable->Controls->Add(lblChenhLech, 2, 0);

        lblSoGiaoDich = gcnew Label();
        lblSoGiaoDich->Text = L"Số giao dịch: 0";
        lblSoGiaoDich->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
        lblSoGiaoDich->ForeColor = Color::DarkOrange;
        lblSoGiaoDich->TextAlign = ContentAlignment::MiddleLeft;
        lblSoGiaoDich->AutoSize = false;
        lblSoGiaoDich->Dock = DockStyle::Fill;
        summaryTable->Controls->Add(lblSoGiaoDich, 3, 0);

        // ================= PANEL FILTER =================
        Panel^ panelFilter = gcnew Panel();
        panelFilter->Dock = DockStyle::Fill;
        panelFilter->BackColor = Color::FromArgb(240, 240, 240);
        panelFilter->Margin = System::Windows::Forms::Padding(0);

        Label^ lblThang = gcnew Label();
        lblThang->Text = L"Tháng:";
        lblThang->Location = Point(20, 20);
        lblThang->Size = Drawing::Size(50, 25);
        panelFilter->Controls->Add(lblThang);

        cboThang = gcnew ComboBox();
        cboThang->Location = Point(80, 15);
        cboThang->Size = Drawing::Size(100, 30);
        cboThang->DropDownStyle = ComboBoxStyle::DropDownList;
        for (int i = 1; i <= 12; i++)
            cboThang->Items->Add(L"Tháng " + i);
        cboThang->SelectedIndex = DateTime::Now.Month - 1;
        panelFilter->Controls->Add(cboThang);

        btnCapNhat = gcnew Button();
        btnCapNhat->Text = L"Cập nhật";
        btnCapNhat->Location = Point(200, 12);
        btnCapNhat->Size = Drawing::Size(100, 32);
        btnCapNhat->BackColor = Color::FromArgb(0, 150, 110);
        btnCapNhat->ForeColor = Color::White;
        btnCapNhat->FlatStyle = FlatStyle::Flat;
        btnCapNhat->Click += gcnew EventHandler(this, &BaoCaoControl::btnCapNhat_Click);
        panelFilter->Controls->Add(btnCapNhat);

        lblDebug = gcnew Label();
        lblDebug->Location = Point(350, 10);
        lblDebug->AutoSize = true;
        lblDebug->Font = gcnew Drawing::Font(L"Segoe UI", 8, FontStyle::Italic);
        lblDebug->ForeColor = Color::Gray;
        lblDebug->Visible = false; // đổi thành true nếu muốn debug
        panelFilter->Controls->Add(lblDebug);

        lblDanhMuc = gcnew Label();
        lblDanhMuc->Location = Point(350, 30);
        lblDanhMuc->AutoSize = true;
        lblDanhMuc->Font = gcnew Drawing::Font(L"Segoe UI", 8, FontStyle::Italic);
        lblDanhMuc->ForeColor = Color::DarkBlue;
        lblDanhMuc->Visible = false; // đổi thành true nếu muốn debug
        panelFilter->Controls->Add(lblDanhMuc);

        // ================= DATAGRIDVIEW =================
        dgvThongKe = gcnew DataGridView();
        dgvThongKe->Dock = DockStyle::Fill;
        dgvThongKe->Margin = System::Windows::Forms::Padding(0);
        dgvThongKe->AllowUserToAddRows = false;
        dgvThongKe->ReadOnly = true;
        dgvThongKe->BackgroundColor = Color::White;
        dgvThongKe->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
        dgvThongKe->ColumnHeadersHeight = 35;
        dgvThongKe->ColumnHeadersVisible = true;
        dgvThongKe->RowHeadersVisible = false;
        dgvThongKe->EnableHeadersVisualStyles = false;
        dgvThongKe->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

        // Style header
        dgvThongKe->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
        dgvThongKe->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
        dgvThongKe->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(0, 150, 110);
        dgvThongKe->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;

        // Style dữ liệu
        dgvThongKe->DefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 9);
        dgvThongKe->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
        dgvThongKe->RowTemplate->Height = 28;

        // Tạo cột
        dgvThongKe->Columns->Clear();

        DataGridViewTextBoxColumn^ colDanhMuc = gcnew DataGridViewTextBoxColumn();
        colDanhMuc->Name = L"DanhMuc";
        colDanhMuc->HeaderText = L"Danh mục";
        colDanhMuc->FillWeight = 30;
        colDanhMuc->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleLeft;
        dgvThongKe->Columns->Add(colDanhMuc);

        DataGridViewTextBoxColumn^ colThu = gcnew DataGridViewTextBoxColumn();
        colThu->Name = L"Thu";
        colThu->HeaderText = L"Thu (VND)";
        colThu->FillWeight = 25;
        colThu->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
        dgvThongKe->Columns->Add(colThu);

        DataGridViewTextBoxColumn^ colChi = gcnew DataGridViewTextBoxColumn();
        colChi->Name = L"Chi";
        colChi->HeaderText = L"Chi (VND)";
        colChi->FillWeight = 25;
        colChi->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
        dgvThongKe->Columns->Add(colChi);

        DataGridViewTextBoxColumn^ colChenhLech = gcnew DataGridViewTextBoxColumn();
        colChenhLech->Name = L"ChenhLech";
        colChenhLech->HeaderText = L"Chênh lệch (VND)";
        colChenhLech->FillWeight = 20;
        colChenhLech->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
        dgvThongKe->Columns->Add(colChenhLech);

        // Add control vào rootLayout theo đúng hàng, không dùng Dock Top chồng nhau nữa.
        rootLayout->Controls->Add(panelSummary, 0, 0);
        rootLayout->Controls->Add(panelFilter, 0, 1);
        rootLayout->Controls->Add(dgvThongKe, 0, 2);
        this->Controls->Add(rootLayout);

        CapNhatBaoCao();
    }

    void btnCapNhat_Click(Object^ sender, EventArgs^ e)
    {
        CapNhatBaoCao();
    }

public:
    BaoCaoControl()
    {
        InitializeComponent();
    }
};
