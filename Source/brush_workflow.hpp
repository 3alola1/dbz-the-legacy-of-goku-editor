#pragma once
wxSize MapCanvas::BrushSpacing()const{
 if(frame->mode==1){auto& l=frame->doc.layers[frame->layer];return {std::max(1,int(8/l.sx)),std::max(1,int(8/l.sy))};}
 if(frame->mode==3&&frame->placement>=0&&frame->placement<int(frame->catalog.size())){auto& t=frame->catalog[frame->placement];if(t.kind){auto& im=frame->game->propImage(t.prop.objectId);return {im.w,im.h};}return {16,16};}
 if(frame->mode==7&&frame->stampBrush>=0&&frame->stampBrush<int(frame->stampLibrary.size())){auto& s=frame->stampLibrary[frame->stampBrush];return {std::max(8,s.w),std::max(8,s.h)};}
 if(frame->mode==8&&frame->scriptBrush>=0&&frame->scriptBrush<int(frame->scriptLibrary.size())){auto& z=frame->scriptLibrary[frame->scriptBrush].zone;return {std::max(8,z.x2-z.x1),std::max(8,z.y2-z.y1)};}
 if(frame->mode==4){if(frame->clip.type==6&&frame->groupClipboard)return {std::max(8,frame->groupClipboard->w),std::max(8,frame->groupClipboard->h)};if(frame->clip.type==5)return {frame->clip.w*8,frame->clip.h*8};if(frame->clip.type==1){auto& im=frame->game->propImage(frame->clip.prop.objectId);return {im.w,im.h};}return {16,16};}
 return {8,8};
}
void MapCanvas::PaintBrushPoints(const std::vector<wxPoint>& points){
 if(points.empty())return;
 auto before=frame->doc;std::optional<std::vector<Document>> oldUndo,oldRedo;if(!strokeRecorded){oldUndo=frame->undo;oldRedo=frame->redo;}bool priorRecorded=strokeRecorded;
 try{
  if(!strokeRecorded){frame->Checkpoint();strokeRecorded=true;}
  frame->brushBatch=true;frame->batchPalette=frame->batchTiles=false;
  for(auto p:points){
   if(p.x<0||p.y<0||p.x>=frame->doc.width||p.y>=frame->doc.height)continue;
   switch(frame->mode){
    case 1:case 5:frame->DrawAt(p);break;
    case 3:{auto& t=frame->catalog.at(frame->placement);bool exists=false;if(t.kind){for(auto& o:frame->doc.props)if(o.objectId==t.prop.objectId&&o.x==frame->Snap(p.x)&&o.y==frame->Snap(p.y)){exists=true;break;}}else{for(auto& o:frame->doc.entities)if(o.asset==t.actor.asset&&o.x==frame->Snap(p.x)&&o.y==frame->Snap(p.y)){exists=true;break;}}if(!exists)frame->Place(p);break;}
    case 4:frame->Paste(p);break;
    case 7:frame->GroupPaste(p,frame->stampLibrary.at(frame->stampBrush));break;
    case 8:{auto& z=frame->scriptLibrary.at(frame->scriptBrush).zone;if(frame->Snap(p.x)+z.x2-z.x1<=frame->doc.width&&frame->Snap(p.y)+z.y2-z.y1<=frame->doc.height)frame->PlaceScript(p);break;}
   }
   need(frame->doc.props.size()<=255&&frame->doc.entities.size()<=255,"This brush area exceeds the room's 255 objects per type. Use a smaller area.");
  }
  if(frame->mode==4||frame->mode==7||frame->mode==8)frame->game->save(frame->doc);
  frame->brushBatch=false;
  if(frame->mode==1){int x1=points[0].x,y1=points[0].y,x2=x1,y2=y1;for(auto p:points){x1=std::min(x1,p.x);y1=std::min(y1,p.y);x2=std::max(x2,p.x);y2=std::max(y2,p.y);}frame->PatchTiles(wxRect(wxPoint(x1,y1),wxPoint(x2,y2)).Inflate(16+frame->brushSize*8));}
  else if(frame->mode==5)Refresh();else frame->Rebuild(frame->batchPalette,frame->batchTiles);
 }catch(...){frame->brushBatch=false;frame->doc=std::move(before);if(oldUndo)frame->undo=std::move(*oldUndo);if(oldRedo)frame->redo=std::move(*oldRedo);strokeRecorded=priorRecorded;frame->Rebuild(false);throw;}
}
void MapCanvas::BrushStroke(wxPoint p,bool first){
 auto spacing=BrushSpacing();std::vector<wxPoint> points;
 if(first)lastPaint=p;
 int steps=std::max(1,std::max(abs(p.x-lastPaint.x),abs(p.y-lastPaint.y))/4);
 for(int n=first?0:1;n<=steps;n++){
  wxPoint q{lastPaint.x+(p.x-lastPaint.x)*n/steps,lastPaint.y+(p.y-lastPaint.y)*n/steps};
  if(frame->mode==1||frame->mode==5){auto cell=frame->mode==1?frame->TilePoint(q):wxPoint(int(std::floor(q.x/8.)),int(std::floor(q.y/8.)));if(paintedCells.insert({cell.x,cell.y}).second)points.push_back(q);continue;}
  int cx=int(std::round(double(q.x-down.x)/spacing.x)),cy=int(std::round(double(q.y-down.y)/spacing.y));
  if(paintedCells.insert({cx,cy}).second)points.push_back({frame->Snap(down.x)+cx*spacing.x,frame->Snap(down.y)+cy*spacing.y});
 }
 PaintBrushPoints(points);lastPaint=p;
}
void MapCanvas::RightUp(wxMouseEvent& e){
 if(!boxPainting)return;auto p=World(e.GetPosition());boxPainting=false;if(HasCapture())ReleaseMouse();
 auto spacing=BrushSpacing();int x1=std::max(0,std::min(down.x,p.x)),y1=std::max(0,std::min(down.y,p.y)),x2=std::min(frame->doc.width-1,std::max(down.x,p.x)),y2=std::min(frame->doc.height-1,std::max(down.y,p.y));
 int oldSize=frame->brushSize;
 try{
  std::vector<wxPoint> points;
  if(frame->mode==1){auto a=frame->TilePoint({x1,y1}),b=frame->TilePoint({x2,y2});auto& l=frame->doc.layers[frame->layer];for(int y=a.y;y<=b.y;y++)for(int x=a.x;x<=b.x;x++)points.push_back({int(std::ceil((x*8-l.ox)/l.sx)),int(std::ceil((y*8-l.oy)/l.sy))});}
  else for(int y=y1/8*8;y<=y2;y+=spacing.y)for(int x=x1/8*8;x<=x2;x+=spacing.x)points.push_back({x,y});
  need(points.size()<=65536,"The brush rectangle is too large.");
  if(frame->mode==1||frame->mode==5)frame->brushSize=1;
  PaintBrushPoints(points);frame->brushSize=oldSize;strokeRecorded=false;paintedCells.clear();hasRect=rawHighlight=false;Refresh();
  frame->Status(wxString::Format("Rectangle filled with %zu brush positions. Ctrl+Z undoes the whole fill.",points.size()));
 }catch(const std::exception& ex){frame->brushSize=oldSize;strokeRecorded=false;paintedCells.clear();frame->Error(ex);}
}
void FuryFrame::PickPalette(wxPoint point){
 if(selection<0||objectKind>1||!editing::bounds(*game,doc,{objectKind,selection}).contains(point.x,point.y)){PickRaw(point,true);return;}
 int pickedKind=objectKind,pickedIndex=selection;auto refs=selectedObjects;
 int id=pickedKind?doc.props[pickedIndex].objectId:doc.entities[pickedIndex].asset;
 if(assetSource->GetSelection()!=0){assetSource->SetSelection(0);FilterAssetCatalog();FilterSprites();}
 wxListCtrl* list=pickedKind?props:creatures;
 if(!pickedKind){spriteSearch->ChangeValue("");creatureKinds->SetSelection(0);FilterSprites();}
 long row=-1;
 for(long n=0;n<list->GetItemCount();n++){int item=int(list->GetItemData(n));if(pickedKind?catalog.at(item).kind&&catalog.at(item).prop.objectId==id:item==id){row=n;break;}}
 need(row>=0,"The selected object was not found in its palette.");
 {wxEventBlocker block(list);list->SetItemState(-1,0,wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED);list->SetItemState(row,wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED,wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED);}
 palettes->SetSelection(pickedKind?2:0);list->EnsureVisible(row);
 for(size_t n=0;n<catalog.size();n++)if(pickedKind?catalog[n].kind&&catalog[n].prop.objectId==id:!catalog[n].kind&&catalog[n].actor.asset==id){placement=int(n);break;}
 lastDrawMode=3;mode=0;objectKind=pickedKind;selection=pickedIndex;selectedObjects=std::move(refs);canvas->Refresh();canvas->SetFocus();Status("Object highlighted in its palette. Space restores its placement brush.");
}
