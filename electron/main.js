// 패턴 스튜디오 데스크톱 앱 (Windows / macOS)
const {app,BrowserWindow,ipcMain,shell,session}=require('electron');
const path=require('path'),fs=require('fs');
const OPEN_EXT=/\.(json|emf|ai|pdf|psd|psb)$/i;
let win=null;let pending=[];let updater=null,upd={state:'idle'};
const fileArgs=argv=>argv.slice(1).filter(a=>OPEN_EXT.test(a)&&fs.existsSync(a));
const readOne=p=>({name:path.basename(p),data:fs.readFileSync(p)});
if(!app.requestSingleInstanceLock()){app.quit();}
else{
  app.on('second-instance',(e,argv)=>{const fsx=fileArgs(argv);if(win){if(win.isMinimized())win.restore();win.focus();for(const f of fsx)win.webContents.send('open-file',readOne(f));}});
  app.on('open-file',(e,p)=>{e.preventDefault();if(win&&win.webContents)win.webContents.send('open-file',readOne(p));else pending.push(p);});// macOS
  app.whenReady().then(()=>{
    pending.push(...fileArgs(process.argv));
    // 파일 저장/열기 대화상자(File System Access) 허용
    session.defaultSession.setPermissionRequestHandler((wc,perm,cb)=>cb(true));
    session.defaultSession.setPermissionCheckHandler(()=>true);
    win=new BrowserWindow({width:1600,height:1000,minWidth:1100,minHeight:700,backgroundColor:'#18181b',title:'패턴 스튜디오',autoHideMenuBar:true,
      icon:path.join(__dirname,'..','icons',process.platform==='win32'?'icon.ico':'icon-512.png'),
      webPreferences:{preload:path.join(__dirname,'preload.js'),contextIsolation:true,sandbox:false,spellcheck:false,backgroundThrottling:false}});
    win.setMenuBarVisibility(false);
    // 새 버전 자동 업데이트 (Windows 설치형): 켤 때 확인 → 백그라운드 다운로드 → 다음 실행 때 적용
    if(app.isPackaged&&process.platform==='win32'&&!process.env.PORTABLE_EXECUTABLE_DIR){try{updater=require('electron-updater').autoUpdater;updater.autoInstallOnAppQuit=true;
      const send=st=>{upd=st;if(win&&win.webContents)win.webContents.send('update-status',st);};
      updater.on('checking-for-update',()=>send({state:'checking'}));
      updater.on('update-available',i=>send({state:'downloading',version:i.version,percent:0}));
      updater.on('update-not-available',()=>send({state:'latest'}));
      updater.on('download-progress',p=>send({state:'downloading',version:upd.version,percent:Math.round(p.percent||0)}));
      updater.on('update-downloaded',i=>{send({state:'ready',version:i.version});win.webContents.executeJavaScript(`typeof msg==='function'&&msg('새 버전 ${i.version} 준비됨 — 파일 메뉴에서 바로 적용하거나 앱을 껐다 켜면 적용돼요')`).catch(()=>{});});
      updater.on('error',e=>send({state:'error',message:String(e&&e.message||e).slice(0,200)}));
      updater.checkForUpdates().catch(()=>{});setInterval(()=>updater.checkForUpdates().catch(()=>{}),3*60*60*1000);}catch(e){}}
    win.loadFile(path.join(__dirname,'..','index.html'),{search:'desktop=1'});
    win.webContents.setWindowOpenHandler(({url})=>{shell.openExternal(url);return {action:'deny'};});
    // 다운로드(PSD·AI·PNG 내보내기)는 저장 위치를 물어봄
    session.defaultSession.on('will-download',(e,item)=>{item.setSaveDialogOptions({title:'저장',defaultPath:path.join(app.getPath('documents'),item.getFilename())});});
  });
  ipcMain.handle('pending-files',()=>{const out=pending.map(readOne);pending=[];return out;});
  // 업데이트: 현재 버전 · 지금 확인 · 받은 새 버전 바로 적용
  ipcMain.handle('app-version',()=>app.getVersion());
  ipcMain.handle('update-check',async()=>{if(!updater)return {state:'unsupported'};if(upd.state==='ready'||upd.state==='downloading')return upd;try{await updater.checkForUpdates();}catch(e){return {state:'error',message:String(e&&e.message||e).slice(0,200)};}return upd;});
  ipcMain.handle('update-install',()=>{if(updater&&upd.state==='ready'){setImmediate(()=>updater.quitAndInstall(false,true));return true;}return false;});
  app.on('window-all-closed',()=>app.quit());
}
