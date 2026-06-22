#pragma once
using namespace System;
using namespace System::Text;

public ref class Utils abstract sealed
{
public:
    static String^ ChiLayChuSo(String^ text)
    {
        String^ ketQua = L"";
        for (int i = 0; i < text->Length; i++) {
            if (Char::IsDigit(text[i]))
                ketQua += text[i];
        }
        return ketQua;
    }

    static String^ DinhDangSoTienNhap(String^ text)
    {
        String^ so = ChiLayChuSo(text);
        if (String::IsNullOrEmpty(so)) return L"";
        String^ ketQua = L"";
        int dem = 0;
        for (int i = so->Length - 1; i >= 0; i--) {
            ketQua = so[i] + ketQua;
            dem++;
            if (dem == 3 && i != 0) {
                ketQua = L"." + ketQua;
                dem = 0;
            }
        }
        return ketQua;
    }

    static String^ DinhDangTienHienThi(double soTien)
    {
        long long tien = static_cast<long long>(soTien);
        String^ s = tien.ToString();
        String^ ketQua = L"";
        int dem = 0;
        for (int i = s->Length - 1; i >= 0; i--) {
            ketQua = s[i] + ketQua;
            dem++;
            if (dem == 3 && i != 0) {
                ketQua = L"." + ketQua;
                dem = 0;
            }
        }
        return ketQua + L" VND";
    }

    static double LaySoTienTuText(String^ text)
    {
        String^ so = ChiLayChuSo(text);
        if (String::IsNullOrEmpty(so)) return 0;
        return Convert::ToDouble(so);
    }

    static String^ LamSachGiaTriCSV(String^ text)
    {
        if (text == nullptr) return L"";
        return text->Replace(L",", L" ")->Trim();
    }
};