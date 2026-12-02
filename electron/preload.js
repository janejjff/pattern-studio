const {contextBridge,ipcRenderer}=require('electron');
contextBridge.exposeInMainWorld('native',{
  pending:()=>ipcRenderer.invoke('pending-files'),
  onOpen:cb=>ipcRenderer.on('open-file',(e,x)=>cb(x)),
  platform:process.platform,
  version:()=>ipcRenderer.invoke('app-version'),
  checkUpdate:()=>ipcRenderer.invoke('update-check'),
  installUpdate:()=>ipcRenderer.invoke('update-install'),
  onUpdate:cb=>ipcRenderer.on('update-status',(e,x)=>cb(x))
});
