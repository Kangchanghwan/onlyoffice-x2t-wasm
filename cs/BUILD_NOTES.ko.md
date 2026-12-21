# 빌드 기록 (10.0)

- 시작: cs/main 에서 cs/x2t-10.0 브랜치를 만들고 core/ 를 ONLYOFFICE core ed63e94 로 교체했다.
- 현재 core/ 는 Euro-Office 9.3.2 기반이라서 ONLYOFFICE 원본과 줄 단위로 다르다. 그래서 subtree pull 대신 원본 트리를 통째로 넣고, CryptPad 표시("CryptPad:") 가 붙은 수정만 다시 적용했다.

## 시도 1 (run 45023514222)
- 실패: `unknown flag: --jobs`. 러너에 podman 이 같이 깔려 있어서 build.sh 가 podman 용 옵션을 docker 에도 넘겼다.
- 수정: docker 가 있으면 PARAMS 를 비우도록 build.sh 를 고쳤다.

## 시도 2 (run 45023761459)
- 실패: `Common` 단계에서 `No rule to make target '/core/Common/3dParty/libxml/libxml2/HTMLparser.c'`. 10.0 에서는 libxml2 가 core 안에 없고 `Common/3dParty/libxml/fetch.py` 로 GNOME 저장소에서 받아야 한다.
- 또 `unicodeconverter` 단계에서 `Cannot read /core/Common/base.pri`. 10.0 의 UnicodeConverter.pro 가 Common/base.pri 를 include 한다.
- 수정: `libxml` 단계를 새로 만들고 DesktopEditor 를 복사하는 모든 단계에 libxml 을 덮어 복사하게 했다. unicodeconverter 단계에 core/Common 복사를 추가했다.

## 시도 3 (run 45024680030)
- 실패: unicodeconverter 단계의 `mv /core/UnicodeConverter.o ...: No such file`. 10.0 에서는 base.pri 덕분에 libUnicodeConverter.a 가 build/lib/linux_64 에 바로 생긴다.
- 수정: 그 mv 줄을 지웠다. (libxml, base.pri 문제는 이번에 해결됐고 약 10분 만에 이 단계까지 도달)

## 시도 4 (run 45025616217)
- 실패: `OOXML/Projects/Linux/DocxFormatLib` 단계에서 make 가 2로 종료됐는데, 경고가 너무 많아 로그가 2MiB 제한으로 잘려서 실제 오류 줄이 안 보였다.
- 수정: embuild.sh 의 CFLAGS 에 `-w` 를 넣어 경고를 끄고 다시 돌린다. (이 시도에서 UnicodeConverter, common, graphics, pdffile 등 여러 단계는 통과)

## 시도 5 (run 45026847930)
- 실패: `SheetData.cpp:2306: error: use of undeclared identifier 'DBL_MAX'` (DocxFormatLib). 10.0 소스가 float.h 를 직접 include 하지 않는데 gcc 에서는 다른 헤더를 통해 들어오고 emscripten(libc++)에서는 안 들어온다.
- 수정: embuild.sh 의 CFLAGS 에 `-include float.h` 를 넣어 모든 모듈에서 DBL_MAX 가 보이게 했다.

## 시도 6 (run 45027840522)
- DocxFormatLib 은 통과. 실패: `Common/Network` 에서 `localipc.cpp: fatal error: 'asio.hpp' file not found`. 10.0 에서 새로 생긴 local IPC 소스인데 asio 헤더가 필요하다.
- 수정: x2t 에서 안 쓰는 모듈이라 network.pro 의 LOCAL IPC 블록을 주석 처리했다.

## 시도 7 (run 45028654309)
- Network 통과. 실패: doctrenderer 단계 `drawingfile.h:42: fatal error: '../../PdfFile/PdfFile.h' file not found`. 10.0 의 drawingfile.h 가 PdfFile, XpsFile, DjVuFile, DocxRenderer, OFDFile 헤더를 include 한다.
- 수정: doctrenderer 단계에 그 모듈 디렉터리를 복사했다.

## 시도 8 (run 45030632230)
- 모든 라이브러리 단계(doctrenderer, OFDFile, StarMath 포함) 통과. 마지막 x2t 링크에서 실패: `wasm-ld: error: unknown argument: --exclude-libs`. 10.0 의 base.pri 가 app 링크에 `-Wl,--exclude-libs,ALL` 을 붙인다.
- 수정: base.pri 에서 `CONFIG += clang_no_exclude_libs` 로 그 옵션을 끈다. 이 시도는 약 40분 걸렸다(캐시 없이 전체 빌드).

## 시도 9 (run 45034274400)
- 링크 단계 도달. 실패: `undefined symbol: CDrawingFile::m_sCMapFolder` (libdoctrenderer.a(editors.o)). drawingfile.cpp 가 주석 처리된 목록에 있어서 정적 멤버 정의가 빠졌다.
- 수정: doctrenderer.pri 의 SOURCES 에 drawingfile.cpp 를 다시 넣었다.
- 속도 개선: build 단계를 build-libs(라이브러리 복사까지)와 build(링크)로 나누고, 워크플로에서 build-libs 를 먼저 빌드해 gha 캐시에 올린다. 링크만 고칠 때 40분이 아니라 몇 분이면 되도록 했다.

## 시도 10 (run 45038424631)
- build-libs 를 gha 캐시로 올리는 단계가 68분이 넘도록 끝나지 않아 취소했다(캐시 내보내기가 전체 빌드보다 오래 걸림). gha 캐시 사용을 모두 빼고 build-libs/build 분리만 남겼다.

## 시도 11 (run 45044913039)
- 알려진 마지막 오류(drawingfile.cpp)를 고친 뒤 돌린 실행. 작성 시점에 아직 진행 중이며 로그가 17:18(UTC) 이후로 갱신되지 않았다. 결과는 Actions 에서 확인해야 한다.

## 시도 12 (메인 세션)
- 시도 11 과 그다음 실행은 마지막 링크 단계에서 1시간 넘게 끝나지 않았다. 시도 9 에서 넣은 drawingfile.cpp 가 PDF/XPS/DjVu/OFD 렌더러 전체를 끌어와 바이너리가 커지고, EMULATE_FUNCTION_POINTER_CASTS 와 -Os 최적화가 겹쳐 wasm-opt 가 끝나지 않은 것으로 본다.
- 수정: drawingfile.cpp 를 다시 빼고, 링크 오류의 원인이던 editors.cpp 의 `CDrawingFile::SetCMapFolder(...)` 한 줄만 `#ifndef __EMSCRIPTEN__` 으로 막았다. 이 함수는 서버에서 JS 엔진을 직접 돌릴 때만 쓰인다.
- 결과물(output)을 먼저 빌드하고, 시험(test.js)은 30분 제한으로 따로 돌리도록 순서를 바꿨다.

## 시도 13 (메인 세션)
- 시도 12 는 성공했다(릴리스 cs-x2t-10.0.0-ed63e94). 빌드 2시간 36분, x2t.wasm 57.6MB(brotli 8.3MB).
- 그런데 브라우저에서 열리지 않았다. 두 가지 문제가 있었다.
  1. pre-js.js 의 `new URL(mySrc)` 가 상대 경로에서 오류를 낸다. `new URL(mySrc, document.baseURI)` 로 고쳤다.
  2. `CompileError: size 14087016 > maximum function size 7654321`. 시작할 때 한 번 도는 `__wasm_call_ctors`(전역 초기화)에 -Os 링크 최적화가 모든 정적 초기화 함수를 인라인해 14MB 함수 하나가 됐다. 브라우저(V8)의 함수 크기 한도는 약 7.6MB다. 마지막 링크만 -O1 로 낮춰 인라인을 끈다(라이브러리는 그대로 -Os). 링크 시간이 오래 걸리던 것도 같은 원인으로 본다.

## render bin -> PDF 추가 (브랜치 cs/render-bin-pdf)
- 목적: office-web 앱(`x2tRenderBinToPdf`)이 부르는 `x2t_render_bin_to_pdf_file` 이 우리 x2t 에 없어서(`func is not a function`) docx/xlsx/pptx 의 PDF 내보내기가 안 됐다. 배포본 cs-x2t-10.0.0-ed63e94 의 wasm 에는 이 심볼이 없는 것을 확인했다. (일반 `main1` 로 bin->pdf 를 시도하면 ret=80)
- 구현: 업스트림(wasmtools/office-web)에는 x2t 소스가 없어 구현을 찾을 수 없었다. 서버의 `NExtractTools::bin2pdf`(pdf_image.h, 내부는 `CPdfFile::OnlineWordToPdfFromBinary`)를 그대로 부르는 C 함수를 `wrap-main.cpp` 에 추가했다. 인자는 (render bin 경로, 글꼴 폴더, 출력 PDF 경로). `-sEXPORTED_FUNCTIONS` 에 `_x2t_render_bin_to_pdf_file` 을 추가했다.
- 배포본 릴리스 태그를 덮어쓰지 않도록 이 브랜치의 CI 는 `cs-x2t-10.0.0-ed63e94-renderpdf1` 이라는 별도 prerelease 로 올린다.
- 결과: CI run 50719570984 성공(약 1시간). 산출물 x2t.zip sha256 885df471a76cba32ffbf5008ddd7f2f8f946b5038a2cb00b476e4593098ff619, x2t.wasm 69.6MB, 심볼 x2t_render_bin_to_pdf_file 확인. office-web cs/gate/embed.mjs 에서 docx/doc/xlsx/xls/pptx/ppt 모두 PDF export 가 %PDF- 로 시작하는 바이트(19~47KB)를 돌려줌.
