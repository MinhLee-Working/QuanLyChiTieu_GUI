#pragma once
#include "Utils.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;
using namespace System::Text;
using namespace System::Globalization;

public ref class GiaoDichControl : public UserControl
{
private:
    // Các control
    DateTimePicker^ dtpNgay;
    ComboBox^ cboLoai;
    ComboBox^ cboDanhMuc;
    ComboBox^ cboLocLoai;
    TextBox^ txtSoTien;
    TextBox^ txtGhiChu;
    Button^ btnThem;
    Button^ btnSua;
    Button^ btnXoa;
    Button^ btnLamMoi;
    DataGridView^ dgvGiaoDich;
    array<String^>^ danhMucThu;
    array<String^>^ danhMucChi;


    bool dangDinhDangSoTien;

    // Hàm tiện ích nội bộ
    String^ layDuongDanFileChiTieu()
    {
        String^ path1 = L"chitieu.csv";
        if (File::Exists(path1)) return path1;

        String^ path2 = Path::Combine(Application::StartupPath, L"chitieu.csv");
        if (File::Exists(path2)) return path2;

        String^ path3 = Path::GetFullPath(Path::Combine(Application::StartupPath, L"..\\..\\chitieu.csv"));
        if (File::Exists(path3)) return path3;

        // Nếu máy khác chưa có dataset thì dùng file trong thư mục chạy chương trình.
        // Khi người dùng thêm giao dịch đầu tiên, file này sẽ được tự tạo.
        return path2;
    }

    void docDuLieuTuFile()
    {
        dgvGiaoDich->Rows->Clear();
        String^ duongDan = layDuongDanFileChiTieu();
        if (!File::Exists(duongDan)) {
            // Chưa có dữ liệu: tạo file trống để chương trình không báo lỗi khi chạy trên máy khác.
            try {
                StreamWriter^ writer = gcnew StreamWriter(duongDan, false, gcnew UTF8Encoding(true));
                writer->Close();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Không thể tạo file chitieu.csv: " + ex->Message, L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            return;
        }
        try {
            StreamReader^ reader = gcnew StreamReader(duongDan, Encoding::UTF8);
            int stt = 1;
            while (!reader->EndOfStream) {
                String^ line = reader->ReadLine();
                if (String::IsNullOrEmpty(line) || line->Trim()->Length == 0) continue;
                array<String^>^ parts = line->Split(gcnew array<Char>{ ',' });
                if (parts->Length < 5) continue;
                String^ loai = parts[0]->Trim();
                if (loai->Equals(L"Loai", StringComparison::OrdinalIgnoreCase) ||
                    loai->Equals(L"Loại", StringComparison::OrdinalIgnoreCase))
                    continue;
                String^ danhMuc = parts[1]->Trim();
                String^ soTienText = parts[2]->Trim();
                String^ ghiChu = parts[3]->Trim();
                String^ ngay = parts[4]->Trim();
                double soTien = Utils::LaySoTienTuText(soTienText);
                dgvGiaoDich->Rows->Add(
                    stt.ToString(),
                    ngay,
                    loai,
                    danhMuc,
                    Utils::DinhDangTienHienThi(soTien),
                    ghiChu
                );
                stt++;
            }
            reader->Close();
        }
        catch (Exception^ ex) {
            MessageBox::Show(L"Lỗi đọc file: " + ex->Message, L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void luuDuLieuVaoFile()
    {
        String^ duongDan = layDuongDanFileChiTieu();
        try {
            StreamWriter^ writer = gcnew StreamWriter(duongDan, false, gcnew UTF8Encoding(true));
            for each (DataGridViewRow ^ row in dgvGiaoDich->Rows) {
                if (row->IsNewRow) continue;
                if (row->Cells[1]->Value == nullptr || row->Cells[2]->Value == nullptr ||
                    row->Cells[3]->Value == nullptr || row->Cells[4]->Value == nullptr ||
                    row->Cells[5]->Value == nullptr) continue;
                String^ ngay = row->Cells[1]->Value->ToString();
                String^ loai = row->Cells[2]->Value->ToString();
                String^ danhMuc = row->Cells[3]->Value->ToString();
                String^ soTienText = row->Cells[4]->Value->ToString();
                String^ ghiChu = row->Cells[5]->Value->ToString();
                double soTien = Utils::LaySoTienTuText(soTienText);
                Int64 soTienLuu = Convert::ToInt64(soTien);
                String^ line = Utils::LamSachGiaTriCSV(loai) + L"," +
                    Utils::LamSachGiaTriCSV(danhMuc) + L"," +
                    soTienLuu.ToString() + L"," +
                    Utils::LamSachGiaTriCSV(ghiChu) + L"," +
                    Utils::LamSachGiaTriCSV(ngay);
                writer->WriteLine(line);
            }
            writer->Close();
        }
        catch (Exception^ ex) {
            MessageBox::Show(L"Lỗi lưu file: " + ex->Message, L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }

    void capNhatSTT()
    {
        for (int i = 0; i < dgvGiaoDich->Rows->Count; i++) {
            dgvGiaoDich->Rows[i]->Cells[0]->Value = (i + 1).ToString();
        }
    }

    void capNhatSTTSauLoc()
    {
        int stt = 1;
        for each (DataGridViewRow ^ row in dgvGiaoDich->Rows) {
            if (row->IsNewRow) continue;
            if (row->Visible) {
                row->Cells[0]->Value = stt.ToString();
                stt++;
            }
        }
    }

    void locTheoLoai(String^ loaiCanLoc)
    {
        bool tatCa = (loaiCanLoc == L"Tất cả");
        for each (DataGridViewRow ^ row in dgvGiaoDich->Rows) {
            if (row->IsNewRow) continue;
            if (tatCa) {
                row->Visible = true;
            }
            else {
                String^ loaiRow = row->Cells[2]->Value->ToString();
                row->Visible = (loaiRow == loaiCanLoc);
            }
        }
        capNhatSTTSauLoc();
    }

    void lamMoiNhapLieu()
    {
        txtSoTien->Clear();
        txtGhiChu->Clear();
        cboLoai->SelectedIndex = 0;
        cboDanhMuc->SelectedIndex = 0;
        dtpNgay->Value = DateTime::Now;
        dgvGiaoDich->ClearSelection();
    }

    void chonGiaTriComboBox(ComboBox^ comboBox, String^ giaTri)
    {
        if (String::IsNullOrEmpty(giaTri)) return;
        int index = comboBox->FindStringExact(giaTri);
        if (index >= 0) comboBox->SelectedIndex = index;
        else {
            comboBox->Items->Add(giaTri);
            comboBox->SelectedItem = giaTri;
        }
    }

    // Sự kiện
    void txtSoTien_TextChanged(Object^ sender, EventArgs^ e)
    {
        if (dangDinhDangSoTien) return;
        dangDinhDangSoTien = true;
        String^ textCu = txtSoTien->Text;
        String^ textMoi = Utils::DinhDangSoTienNhap(textCu);
        if (textCu != textMoi) {
            txtSoTien->Text = textMoi;
            txtSoTien->SelectionStart = txtSoTien->Text->Length;
        }
        dangDinhDangSoTien = false;
    }

    void dgvGiaoDich_CellClick(Object^ sender, DataGridViewCellEventArgs^ e)
    {
        if (e->RowIndex < 0) return;
        DataGridViewRow^ row = dgvGiaoDich->Rows[e->RowIndex];
        if (row == nullptr || row->IsNewRow) return;
        if (row->Cells[1]->Value == nullptr || row->Cells[2]->Value == nullptr ||
            row->Cells[3]->Value == nullptr || row->Cells[4]->Value == nullptr ||
            row->Cells[5]->Value == nullptr) return;

        String^ ngayText = row->Cells[1]->Value->ToString();
        String^ loai = row->Cells[2]->Value->ToString();
        String^ danhMuc = row->Cells[3]->Value->ToString();
        String^ soTienText = row->Cells[4]->Value->ToString();
        String^ ghiChu = row->Cells[5]->Value->ToString();

        try {
            dtpNgay->Value = DateTime::ParseExact(ngayText, L"dd/MM/yyyy", CultureInfo::InvariantCulture);
        }
        catch (...) {
            dtpNgay->Value = DateTime::Now;
        }
        chonGiaTriComboBox(cboLoai, loai);
        chonGiaTriComboBox(cboDanhMuc, danhMuc);
        txtSoTien->Text = Utils::DinhDangSoTienNhap(soTienText);
        txtGhiChu->Text = ghiChu;
    }

    void btnThem_Click(Object^ sender, EventArgs^ e)
    {
        double soTien = Utils::LaySoTienTuText(txtSoTien->Text);
        if (soTien <= 0) {
            MessageBox::Show(L"Vui lòng nhập số tiền hợp lệ.", L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        if (cboLoai->SelectedItem == nullptr || cboDanhMuc->SelectedItem == nullptr) {
            MessageBox::Show(L"Vui lòng chọn loại giao dịch và danh mục.", L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        int stt = dgvGiaoDich->Rows->Count + 1;
        String^ ngay = dtpNgay->Value.ToString(L"dd/MM/yyyy");
        String^ loai = cboLoai->SelectedItem->ToString();
        String^ danhMuc = cboDanhMuc->SelectedItem->ToString();
        String^ ghiChu = txtGhiChu->Text;
        dgvGiaoDich->Rows->Add(
            stt.ToString(),
            ngay,
            loai,
            danhMuc,
            Utils::DinhDangTienHienThi(soTien),
            ghiChu
        );
        // Cập nhật tổng kết và lưu
        capNhatSTT(); // có thể không cần vì thêm vào cuối nhưng vẫn nên có
        luuDuLieuVaoFile();
        lamMoiNhapLieu();
        DataChanged(this, EventArgs::Empty);
        MessageBox::Show(L"Đã thêm giao dịch thành công.", L"Thông báo", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void btnSua_Click(Object^ sender, EventArgs^ e)
    {
        if (dgvGiaoDich->SelectedRows->Count == 0) {
            MessageBox::Show(L"Vui lòng chọn một giao dịch cần sửa.", L"Thông báo", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        double soTien = Utils::LaySoTienTuText(txtSoTien->Text);
        if (soTien <= 0) {
            MessageBox::Show(L"Vui lòng nhập số tiền hợp lệ.", L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        if (cboLoai->SelectedItem == nullptr || cboDanhMuc->SelectedItem == nullptr) {
            MessageBox::Show(L"Vui lòng chọn loại giao dịch và danh mục.", L"Lỗi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        DataGridViewRow^ row = dgvGiaoDich->SelectedRows[0];
        row->Cells[1]->Value = dtpNgay->Value.ToString(L"dd/MM/yyyy");
        row->Cells[2]->Value = cboLoai->SelectedItem->ToString();
        row->Cells[3]->Value = cboDanhMuc->SelectedItem->ToString();
        row->Cells[4]->Value = Utils::DinhDangTienHienThi(soTien);
        row->Cells[5]->Value = txtGhiChu->Text;
        luuDuLieuVaoFile();
        lamMoiNhapLieu();
        DataChanged(this, EventArgs::Empty);
        MessageBox::Show(L"Đã sửa giao dịch thành công.", L"Thông báo", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void btnXoa_Click(Object^ sender, EventArgs^ e)
    {
        if (dgvGiaoDich->SelectedRows->Count == 0) {
            MessageBox::Show(L"Vui lòng chọn một giao dịch cần xóa.", L"Thông báo", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        DataGridViewRow^ row = dgvGiaoDich->SelectedRows[0];
        String^ ngay = row->Cells[1]->Value->ToString();
        String^ loai = row->Cells[2]->Value->ToString();
        String^ danhMuc = row->Cells[3]->Value->ToString();
        String^ soTien = row->Cells[4]->Value->ToString();
        String^ thongBao = String::Format(L"Bạn có chắc muốn xóa giao dịch này?\n\nNgày: {0}\nLoại: {1}\nDanh mục: {2}\nSố tiền: {3}", ngay, loai, danhMuc, soTien);
        if (MessageBox::Show(thongBao, L"Xác nhận xóa", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes) {
            dgvGiaoDich->Rows->Remove(row);
            capNhatSTT();
            luuDuLieuVaoFile();
            lamMoiNhapLieu();
            DataChanged(this, EventArgs::Empty);
            MessageBox::Show(L"Đã xóa giao dịch thành công.", L"Thông báo", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    void btnLamMoi_Click(Object^ sender, EventArgs^ e)
    {
        lamMoiNhapLieu();
    }

    void cboLocLoai_SelectedIndexChanged(Object^ sender, EventArgs^ e)
    {
        if (cboLocLoai->SelectedItem == nullptr) return;
        String^ loai = cboLocLoai->SelectedItem->ToString();
        locTheoLoai(loai);
    }

    // Hàm tạo control
    void InitializeComponent()
    {
        this->Size = Drawing::Size(1020, 480);
        this->MinimumSize = Drawing::Size(800, 400);

        // ===== TABLE LAYOUT PANEL CHÍNH =====
        TableLayoutPanel^ mainTable = gcnew TableLayoutPanel();
        mainTable->Dock = DockStyle::Fill;
        mainTable->ColumnCount = 1;
        mainTable->RowCount = 3;

        mainTable->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 25));
        mainTable->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 70));
        mainTable->RowStyles->Add(gcnew RowStyle(SizeType::Absolute, 35));

        this->Controls->Add(mainTable);

        // ===== HÀNG 0: GROUP NHẬP LIỆU =====
        GroupBox^ groupNhap = gcnew GroupBox();
        groupNhap->Text = L"Thông tin giao dịch";
        groupNhap->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
        groupNhap->Dock = DockStyle::Fill;
        mainTable->Controls->Add(groupNhap, 0, 0);

        TableLayoutPanel^ nhapTable = gcnew TableLayoutPanel();
        nhapTable->Dock = DockStyle::Fill;
        nhapTable->Margin = System::Windows::Forms::Padding(10);
        nhapTable->ColumnCount = 6;
        nhapTable->RowCount = 2;

        nhapTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 60));
        nhapTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 20));
        nhapTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 60));
        nhapTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 20));
        nhapTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Absolute, 80));
        nhapTable->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 40));

        nhapTable->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 50));
        nhapTable->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 50));

        groupNhap->Controls->Add(nhapTable);

        // Hàng 0 của bảng nhập
        Label^ lblNgay = gcnew Label();
        lblNgay->Text = L"Ngày:";
        lblNgay->Dock = DockStyle::Fill;
        lblNgay->TextAlign = ContentAlignment::MiddleLeft;
        nhapTable->Controls->Add(lblNgay, 0, 0);

        dtpNgay = gcnew DateTimePicker();
        dtpNgay->Format = DateTimePickerFormat::Custom;
        dtpNgay->CustomFormat = L"dd/MM/yyyy";
        dtpNgay->Dock = DockStyle::Fill;
        nhapTable->Controls->Add(dtpNgay, 1, 0);

        Label^ lblLoai = gcnew Label();
        lblLoai->Text = L"Loại:";
        lblLoai->Dock = DockStyle::Fill;
        lblLoai->TextAlign = ContentAlignment::MiddleLeft;
        nhapTable->Controls->Add(lblLoai, 2, 0);

        cboLoai = gcnew ComboBox();
        cboLoai->DropDownStyle = ComboBoxStyle::DropDownList;
        cboLoai->Items->Add(L"Thu");
        cboLoai->Items->Add(L"Chi");
        cboLoai->SelectedIndex = 0;
        cboLoai->Dock = DockStyle::Fill;
        cboLoai->SelectedIndexChanged += gcnew EventHandler(this, &GiaoDichControl::cboLoai_SelectedIndexChanged);
        nhapTable->Controls->Add(cboLoai, 3, 0);

        Label^ lblDanhMuc = gcnew Label();
        lblDanhMuc->Text = L"Danh mục:";
        lblDanhMuc->Dock = DockStyle::Fill;
        lblDanhMuc->TextAlign = ContentAlignment::MiddleLeft;
        nhapTable->Controls->Add(lblDanhMuc, 4, 0);

        cboDanhMuc = gcnew ComboBox();
        cboDanhMuc->DropDownStyle = ComboBoxStyle::DropDownList;
        cboDanhMuc->Dock = DockStyle::Fill;
        nhapTable->Controls->Add(cboDanhMuc, 5, 0);

        // Hàng 1 của bảng nhập
        Label^ lblSoTien = gcnew Label();
        lblSoTien->Text = L"Số tiền:";
        lblSoTien->Dock = DockStyle::Fill;
        lblSoTien->TextAlign = ContentAlignment::MiddleLeft;
        nhapTable->Controls->Add(lblSoTien, 0, 1);

        txtSoTien = gcnew TextBox();
        txtSoTien->Dock = DockStyle::Fill;
        txtSoTien->TextChanged += gcnew EventHandler(this, &GiaoDichControl::txtSoTien_TextChanged);
        nhapTable->Controls->Add(txtSoTien, 1, 1);

        Label^ lblGhiChu = gcnew Label();
        lblGhiChu->Text = L"Ghi chú:";
        lblGhiChu->Dock = DockStyle::Fill;
        lblGhiChu->TextAlign = ContentAlignment::MiddleLeft;
        nhapTable->Controls->Add(lblGhiChu, 2, 1);

        txtGhiChu = gcnew TextBox();
        txtGhiChu->Dock = DockStyle::Fill;
        nhapTable->Controls->Add(txtGhiChu, 3, 1);

        Panel^ buttonPanel = gcnew Panel();
        buttonPanel->Dock = DockStyle::Fill;
        nhapTable->Controls->Add(buttonPanel, 4, 1);
        nhapTable->SetColumnSpan(buttonPanel, 2);

        btnThem = gcnew Button();
        btnThem->Text = L"Thêm";
        btnThem->Size = Drawing::Size(85, 30);
        btnThem->Location = Point(20, 5);
        btnThem->BackColor = Color::FromArgb(0, 150, 110);
        btnThem->ForeColor = Color::White;
        btnThem->FlatStyle = FlatStyle::Flat;
        btnThem->Click += gcnew EventHandler(this, &GiaoDichControl::btnThem_Click);
        buttonPanel->Controls->Add(btnThem);

        btnSua = gcnew Button();
        btnSua->Text = L"Sửa";
        btnSua->Size = Drawing::Size(85, 30);
        btnSua->Location = Point(115, 5);
        btnSua->BackColor = Color::FromArgb(0, 150, 110);
        btnSua->ForeColor = Color::White;
        btnSua->FlatStyle = FlatStyle::Flat;
        btnSua->Click += gcnew EventHandler(this, &GiaoDichControl::btnSua_Click);
        buttonPanel->Controls->Add(btnSua);

        btnXoa = gcnew Button();
        btnXoa->Text = L"Xóa";
        btnXoa->Size = Drawing::Size(85, 30);
        btnXoa->Location = Point(210, 5);
        btnXoa->BackColor = Color::FromArgb(0, 150, 110);
        btnXoa->ForeColor = Color::White;
        btnXoa->FlatStyle = FlatStyle::Flat;
        btnXoa->Click += gcnew EventHandler(this, &GiaoDichControl::btnXoa_Click);
        buttonPanel->Controls->Add(btnXoa);

        btnLamMoi = gcnew Button();
        btnLamMoi->Text = L"Làm mới";
        btnLamMoi->Size = Drawing::Size(85, 30);
        btnLamMoi->Location = Point(305, 5);
        btnLamMoi->BackColor = Color::FromArgb(0, 150, 110);
        btnLamMoi->ForeColor = Color::White;
        btnLamMoi->FlatStyle = FlatStyle::Flat;
        btnLamMoi->Click += gcnew EventHandler(this, &GiaoDichControl::btnLamMoi_Click);
        buttonPanel->Controls->Add(btnLamMoi);

        // ===== HÀNG 1: DATA GRID VIEW =====
        dgvGiaoDich = gcnew DataGridView();
        dgvGiaoDich->Dock = DockStyle::Fill;
        dgvGiaoDich->AllowUserToAddRows = false;
        dgvGiaoDich->ReadOnly = true;
        dgvGiaoDich->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvGiaoDich->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
        dgvGiaoDich->BackgroundColor = Color::White;
        dgvGiaoDich->CellClick += gcnew DataGridViewCellEventHandler(this, &GiaoDichControl::dgvGiaoDich_CellClick);
        dgvGiaoDich->Columns->Add(L"STT", L"STT");
        dgvGiaoDich->Columns->Add(L"Ngay", L"Ngày");
        dgvGiaoDich->Columns->Add(L"Loai", L"Loại");
        dgvGiaoDich->Columns->Add(L"DanhMuc", L"Danh mục");
        dgvGiaoDich->Columns->Add(L"SoTien", L"Số tiền");
        dgvGiaoDich->Columns->Add(L"GhiChu", L"Ghi chú");
        mainTable->Controls->Add(dgvGiaoDich, 0, 1);

        // ===== HÀNG 2: PANEL LỌC =====
        Panel^ panelLoc = gcnew Panel();
        panelLoc->Dock = DockStyle::Fill;
        panelLoc->BackColor = Color::FromArgb(240, 240, 240);
        mainTable->Controls->Add(panelLoc, 0, 2);

        Label^ lblLoc = gcnew Label();
        lblLoc->Text = L"Lọc:";
        lblLoc->Location = Point(10, 6);
        lblLoc->Size = Drawing::Size(40, 25);
        panelLoc->Controls->Add(lblLoc);

        cboLocLoai = gcnew ComboBox();
        cboLocLoai->Location = Point(55, 3);
        cboLocLoai->Size = Drawing::Size(120, 30);
        cboLocLoai->DropDownStyle = ComboBoxStyle::DropDownList;
        cboLocLoai->Items->Add(L"Tất cả");
        cboLocLoai->Items->Add(L"Thu");
        cboLocLoai->Items->Add(L"Chi");
        cboLocLoai->SelectedIndex = 0;
        cboLocLoai->SelectedIndexChanged += gcnew EventHandler(this, &GiaoDichControl::cboLocLoai_SelectedIndexChanged);
        panelLoc->Controls->Add(cboLocLoai);

        // Đọc dữ liệu
        docDuLieuTuFile();
    }

    void GiaoDichControl_Resize(Object^ sender, EventArgs^ e)
    {
        this->Refresh();
    }

    void CapNhatDanhMucTheoLoai()
    {
        if (cboLoai->SelectedItem == nullptr) return;

        String^ loai = cboLoai->SelectedItem->ToString();
        cboDanhMuc->Items->Clear();

        array<String^>^ danhMucHienTai = (loai == L"Thu") ? danhMucThu : danhMucChi;

        for each (String ^ item in danhMucHienTai)
            cboDanhMuc->Items->Add(item);

        if (cboDanhMuc->Items->Count > 0)
            cboDanhMuc->SelectedIndex = 0;
    }

    void cboLoai_SelectedIndexChanged(Object^ sender, EventArgs^ e)
    {
        CapNhatDanhMucTheoLoai();
    }


public:
    // Sự kiện thông báo khi dữ liệu thay đổi
    event EventHandler^ DataChanged;

    // Properties cho tổng thu/chi
    property double TongThu {
        double get() {
            double sum = 0;
            for each (DataGridViewRow ^ row in dgvGiaoDich->Rows) {
                if (row->IsNewRow) continue;
                if (row->Cells[2]->Value->ToString() == L"Thu")
                    sum += Utils::LaySoTienTuText(row->Cells[4]->Value->ToString());
            }
            return sum;
        }
    }

    property double TongChi {
        double get() {
            double sum = 0;
            for each (DataGridViewRow ^ row in dgvGiaoDich->Rows) {
                if (row->IsNewRow) continue;
                if (row->Cells[2]->Value->ToString() == L"Chi")
                    sum += Utils::LaySoTienTuText(row->Cells[4]->Value->ToString());
            }
            return sum;
        }
    }

    // Constructor
    GiaoDichControl()
    {
        dangDinhDangSoTien = false;
        InitializeComponent();

        // Khởi tạo danh sách danh mục theo loại
        danhMucThu = gcnew array<String^>{ L"Lương", L"Trợ cấp", L"Thưởng", L"Thu nhập phụ", L"Đầu tư", L"Thu nhập tạm" };
        danhMucChi = gcnew array<String^>{ L"Ăn uống", L"Di chuyển", L"Học tập", L"Mua sắm", L"Sức khỏe", L"Tiền nhà", L"Tiền điện", L"Phí liên lạc", L"Quần áo", L"Mỹ phẩm", L"Phí giao lưu", L"Y tế" };

        // Cập nhật danh mục ban đầu (loại mặc định là "Thu")
        CapNhatDanhMucTheoLoai();
    }
};
