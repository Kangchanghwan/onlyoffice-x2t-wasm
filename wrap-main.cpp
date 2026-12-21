extern "C" {
    int main1(char* xmlPath) {
        char *argv[2] = {
            "",
            xmlPath
        };

        return main(2, argv);
    }
}

// [cs] render bin (sdkjs asc_nativeGetPDF 결과) -> CPdfFile -> PDF.
// 서버의 bin2pdf 와 같은 코드(OnlineWordToPdfFromBinary)를 브라우저에서 바로 부른다.
//   sBin: render bin 파일, sFontDir: 글꼴 폴더(끝에 '/'), sPdf: 쓸 PDF 경로
extern "C" {
    int x2t_render_bin_to_pdf_file(const char* sBin, const char* sFontDir, const char* sPdf) {
        NExtractTools::InputParams oParams;
        std::string sFontDirU8(sFontDir), sBinU8(sBin), sPdfU8(sPdf);
        oParams.m_sFontDir = new std::wstring(UTF8_TO_U(sFontDirU8));
        oParams.m_bIsNoBase64 = new bool(true);
        NExtractTools::ConvertParams oConvert;
        oConvert.m_sTempDir = L"/working/pdf_tmp";
        oConvert.m_sThemesDir = L"/working/themes";
        std::wstring wFrom = UTF8_TO_U(sBinU8);
        std::wstring wTo = UTF8_TO_U(sPdfU8);
        return (int)NExtractTools::bin2pdf(wFrom, wTo, oParams, oConvert);
    }
}
