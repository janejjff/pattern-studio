const {contextBridge,ipcRenderer}=require('electron');
contextBridge.exposeInMainWorld('native',{
  pending:()=>ipcRenderer.invoke('pending-files'),
  onOpen:cb=>ipcRenderer.on('open-file',(e,x)=>cb(x)),
  platform:process.platform
});
