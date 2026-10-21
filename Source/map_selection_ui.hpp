#pragma once
void FuryFrame::SetSelectionScope(int scope){
 if(canvas->dragging||canvas->recting){Status("Finish the mouse selection or drag before changing selection mode.");selectionScopeControl->SetSelection(selectionScope);return;}
 selectionScope=std::clamp(scope,0,4);selectionScopeControl->SetSelection(selectionScope);GetMenuBar()->Check(ID_SELECT_STACK,selectionScope==0);selectedObjects.clear();selection=-1;canvas->hasRect=canvas->rawHighlight=false;ObjectList();Properties();canvas->Refresh();Status(selectionScope==0?"Full stack selection ON: visible layers and objects at each position. A selects only the top object/tile.":selectionScope==4?"Top-only selection: ground below selected objects/tiles is protected. A selects the full stack.":"Selection scope changed; A switches between top-only and full-stack selection.");
}
void FuryFrame::ToggleStackSelection(){
 if(!loaded){SetSelectionScope(selectionScope==0?4:0);return;}if(canvas->dragging||canvas->recting){Status("Finish the mouse selection or drag before pressing A.");return;}
 bool rectangle=canvas->hasRect;auto tileRect=canvas->tileRect;auto refs=CurrentSelection();int oldKind=objectKind,oldIndex=selection;editing::Box area;if(rectangle)area=SelectionArea();int next=selectionScope==0?4:0;SetSelectionScope(next);
 if(rectangle){canvas->hasRect=true;canvas->tileRect=tileRect;SelectArea(area,false);if(next==4&&area.w==8&&area.h==8&&!refs.empty()){editing::Ref chosen=refs.front();for(auto r:refs)if(r.kind==oldKind&&r.index==oldIndex)chosen=r;selectedObjects={chosen};objectKind=chosen.kind;selection=chosen.index;canvas->hasRect=false;}}
 else if(!refs.empty()){selectedObjects=refs;objectKind=oldKind;selection=oldIndex;if(next==0){wxPoint p=canvas->down;auto b=editing::bounds(*game,doc,refs.front());if(!b.contains(p.x,p.y))p={b.x+b.w/2,b.y+b.h/2};canvas->hasRect=true;canvas->tileRect=wxRect(TilePoint(p),wxSize(1,1));SelectArea(SelectionArea(),false);}}
 kinds->SetSelection(objectKind);ObjectList();Properties();canvas->Refresh();Status(next==0?"Full stack selection ON: visible layers and objects. Press A for top-only.":"Top-only selection ON: lower layers and ground are protected. Press A for full stack.");
}
editing::Stamp FuryFrame::CaptureSelection(editing::Box area,const std::vector<editing::Ref>& refs,bool tiles)const{return selectionScope==4?editing::captureTop(*game,doc,area,refs,tiles,SelectedLayers()):editing::capture(*game,doc,area,refs,tiles,SelectedLayers());}
void FuryFrame::ClearSelectionTiles(Document& next,editing::Box area,const editing::Stamp& stamp){if(selectionScope==4)editing::clearCapturedTiles(*game,next,area,stamp);else editing::clearSelection(*game,next,area,{},true,SelectedLayers());}
Rect FuryFrame::NewExitFromSelection()const{
 int px=std::clamp(Snap(contextPoint.x),0,doc.width-1),py=std::clamp(Snap(contextPoint.y),0,doc.height-1);auto value=game->newExit(px,py,doc.id,px,py);value.x2=std::min(value.x2,doc.width);value.y2=std::min(value.y2,doc.height);
 if(canvas->hasRect){auto area=SelectionArea();value.x1=std::clamp(area.x,0,doc.width);value.y1=std::clamp(area.y,0,doc.height);value.x2=std::clamp(area.x+area.w,0,doc.width);value.y2=std::clamp(area.y+area.h,0,doc.height);need(value.x2>value.x1&&value.y2>value.y1,"Select an exit area inside the room.");}return value;
}
std::filesystem::path FuryFrame::TilesetFolder()const{
 auto parent=std::filesystem::path(sourcePath.ToStdWstring()).parent_path();auto app=std::filesystem::path(wxStandardPaths::Get().GetExecutablePath().ToStdWstring()).parent_path();if(parent.filename()==L"Games"&&(std::filesystem::equivalent(parent.parent_path(),app.parent_path())||std::filesystem::exists(parent.parent_path()/L"Tilesets")))return parent.parent_path()/L"Tilesets";return parent/L"Tilesets";
}
