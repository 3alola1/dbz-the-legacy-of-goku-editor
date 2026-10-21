#pragma once
#include "game_libraries.hpp"
#include <wx/imaglist.h>
#include <wx/listctrl.h>
inline std::map<int,std::string> PortraitLabels(fury::library::SourceGame& source){
 std::map<int,std::string> result;auto add=[&](int id,const std::string& text){auto colon=text.find(':');if(id>=8&&colon>0&&colon<35&&!result.count(id)){auto label=text.substr(0,colon);if(label.find('%')==std::string::npos&&label.find('\n')==std::string::npos)result[id]=label;}};
 if(source.legacy){for(auto&[a,c]:source.dialogues)for(auto& line:c.lines)add(line.speaker,line.text);}
 else{fury::ROM game(source.bytes);for(int n=0;n<std::min(54,game.formCount);n++){auto at=game.formTable+n*24;auto asset=fury::get16(game.bytes,at+14);for(int e=0;e<6;e++){int id=game.bytes[at+16+e];if(id>=8&&id<=162&&!result.count(id))result[id]=game.spriteName(asset)+" / expression "+std::to_string(e+1);}}fury::story::Book book(source.bytes);for(int n=0;n<int(book.resources.size());n++)try{auto scene=book.open(n);for(auto& line:scene.steps){std::string text;for(auto c:line.text){if(c>=128)break;text+=char(c);}add(line.speaker,text);}}catch(...){} }
 return result;
}
class PortraitBrowser:public wxDialog{public:
 fury::library::SourceGame& game;wxTextCtrl* search;wxListCtrl* list;wxImageList images;std::map<int,std::string> names;int chosen=-1;
 PortraitBrowser(wxWindow* parent,fury::library::SourceGame& source):wxDialog(parent,wxID_ANY,source.legacy?"LoG II - all character portraits":"Buu's Fury - all character portraits",wxDefaultPosition,wxSize(920,720),wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),game(source),images(64,64,true),names(PortraitLabels(source)){
  SetMinSize({600,450});auto s=new wxBoxSizer(wxVERTICAL);search=new wxTextCtrl(this,wxID_ANY);search->SetHint("Search character, expression or portrait ID");s->Add(search,0,wxEXPAND|wxALL,10);list=new wxListCtrl(this,wxID_ANY,wxDefaultPosition,wxDefaultSize,wxLC_ICON|wxLC_SINGLE_SEL);list->SetImageList(&images,wxIMAGE_LIST_NORMAL);s->Add(list,1,wxEXPAND|wxLEFT|wxRIGHT,10);
  for(int id=8;id<=(game.legacy?114:162);id++)images.Add(wxBitmap(WxImage(game.portrait(id))));
  s->Add(new wxStaticText(this,wxID_ANY,"Every portrait in this game's table is shown, including NPCs and expressions. Double-click to choose."),0,wxALL,10);s->Add(CreateSeparatedButtonSizer(wxOK|wxCANCEL),0,wxEXPAND|wxALL,10);SetSizer(s);search->Bind(wxEVT_TEXT,[this](wxCommandEvent&){Filter();});list->Bind(wxEVT_LIST_ITEM_ACTIVATED,[this](wxListEvent&e){chosen=int(list->GetItemData(e.GetIndex()));EndModal(wxID_OK);});Bind(wxEVT_BUTTON,[this](wxCommandEvent&){auto row=list->GetNextItem(-1,wxLIST_NEXT_ALL,wxLIST_STATE_SELECTED);if(row>=0){chosen=int(list->GetItemData(row));EndModal(wxID_OK);}},wxID_OK);Filter();
 }
 ~PortraitBrowser(){list->SetImageList(nullptr,wxIMAGE_LIST_NORMAL);}
 void Filter(){list->DeleteAllItems();auto q=search->GetValue().Lower();for(int id=8;id<=(game.legacy?114:162);id++){auto found=names.find(id);auto name=wxString::FromUTF8(found==names.end()?"Original character icon":found->second)+wxString::Format(" | portrait %d",id);if(!q.empty()&&!name.Lower().Contains(q))continue;auto row=list->InsertItem(list->GetItemCount(),name,id-8);list->SetItemData(row,id);}}
};
inline int BrowsePortrait(wxWindow* parent,fury::ROM& game){fury::library::SourceGame source(game.bytes,false);PortraitBrowser picker(parent,source);return picker.ShowModal()==wxID_OK?picker.chosen:-1;}
class MusicBrowser:public wxDialog{public:wxTextCtrl* search;wxListBox* list;fury::ROM& game;int chosen=-1;
 MusicBrowser(wxWindow* parent,fury::ROM& g):wxDialog(parent,wxID_ANY,"Find background music",wxDefaultPosition,wxSize(800,580),wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),game(g){auto s=new wxBoxSizer(wxVERTICAL);search=new wxTextCtrl(this,wxID_ANY);search->SetHint("Search music by location, source game or track ID");s->Add(search,0,wxEXPAND|wxALL,10);list=new wxListBox(this,wxID_ANY);s->Add(list,1,wxEXPAND|wxALL,10);s->Add(new wxStaticText(this,wxID_ANY,"Labels use the actual locations that play each track. The ROM does not store official soundtrack titles."),0,wxALL,10);s->Add(CreateSeparatedButtonSizer(wxOK|wxCANCEL),0,wxEXPAND|wxALL,10);SetSizer(s);search->Bind(wxEVT_TEXT,[this](wxCommandEvent&){Filter();});auto pick=[this](wxCommandEvent&){int row=list->GetSelection();if(row>=0){chosen=int(intptr_t(list->GetClientData(row)))-1;EndModal(wxID_OK);}};list->Bind(wxEVT_LISTBOX_DCLICK,pick);Bind(wxEVT_BUTTON,pick,wxID_OK);Filter();}
 void Filter(){list->Clear();auto q=search->GetValue().Lower();for(int id=0;id<game.musicCount;id++){auto name=wxString::FromUTF8(game.musicName(id));if(!q.empty()&&!name.Lower().Contains(q))continue;int row=list->Append(name);list->SetClientData(row,(void*)(intptr_t)(id+1));}}
};
