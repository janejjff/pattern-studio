# 패턴 스튜디오

의류 패턴(EMF·AI)을 실사이즈로 불러와 피스별 도안을 편집하고, 마카(원단 배치)와 PSD·AI 출력까지 하는 도구.

## 쓰는 법
- **웹 앱 (PC·휴대폰)**: GitHub Pages 주소로 접속 → 크롬 주소창의 "앱 설치" 또는 휴대폰 "홈 화면에 추가". 한 번 열면 오프라인에서도 열림. 휴대폰은 자동으로 모바일 화면(`mobile.html`)으로 바뀜.
- **데스크톱 앱 (Windows·Mac)**: [Releases](https://github.com/janejjff/pattern-studio/releases)에서 `PatternStudio-…-setup-x64.exe`(설치형, 자동 업데이트) 또는 `PatternStudio-…-portable-x64.exe`(설치 없이 실행) 다운로드. `.emf`·`.json` 파일을 더블클릭하면 바로 열림.

## 파일
| 파일 | 내용 |
|---|---|
| `index.html` | PC 편집기 (단일 파일) |
| `mobile.html` | 모바일 편집기 (터치·핀치 줌) |
| `manifest.webmanifest`, `sw.js`, `icons/` | 설치형 웹 앱(PWA) 설정 |
| `electron/` | 데스크톱 앱 껍데기 |
| `.github/workflows/` | `pages.yml` = 웹 배포, `desktop.yml` = exe·dmg 빌드 |

## 업데이트 (전부 자동)
`index.html` / `mobile.html`을 바꿔서 `main`에 올리기만 하면:
1. **웹 앱**: 1~2분 뒤 자동 배포. 설치한 웹 앱도 다음에 열 때 새 버전으로 열림.
2. **데스크톱 앱(Windows 설치형)**: 버전 자동 증가 → exe 자동 빌드 → 켤 때 새 버전 받아서 다음 실행 때 적용.
3. portable exe·Mac은 자동 업데이트가 안 됨 → Releases에서 새로 받기.

## 로컬에서 데스크톱 앱 실행
```
npm install
npm start
```
