void UTideScreen::Assemble(){
 if(!Flow.IsValid())return;
 auto& f=*Flow.Get();
 const TCHAR* pages[]={TEXT(""),TEXT("MainMenu"),TEXT("GameHUD"),TEXT("Inventory"),TEXT("HowToPlay"),TEXT("Settings"),TEXT("EscapeRoute"),TEXT("GameOver"),TEXT("Credits")};
 for(int i=1;i<=8;i++)if(f.Page==pages[i])KitPage=i;
 if(!KitPage)return;
 if(!WidgetTree)WidgetTree=NewObject<UWidgetTree>(this);
 auto* safe=WidgetTree->ConstructWidget<USafeZone>();
 WidgetTree->RootWidget=safe;safe->SetSidesToPad(true,true,true,true);
 auto* fit=WidgetTree->ConstructWidget<UScaleBox>();fit->SetStretch(EStretch::ScaleToFit);
 safe->AddChild(fit);
 auto* bounds=WidgetTree->ConstructWidget<USizeBox>();bounds->SetWidthOverride(1920);bounds->SetHeightOverride(1080);
 fit->AddChild(bounds);Canvas=WidgetTree->ConstructWidget<UCanvasPanel>();bounds->AddChild(Canvas);
 for(auto font:FontFiles){
 FString path=FPaths::ProjectPluginsDir()/TEXT("TideUI/Resources/Fonts")/font;
 Faces.Add(MakeShared<FStandaloneCompositeFont>(FName("Regular"),path,EFontHinting::Default,EFontLoadingPolicy::LazyLoad));}
 auto place=[&](UWidget* w,int id,float x,float y,float width,float height,int z){
 auto* sl=Canvas->AddChildToCanvas(w);sl->SetAnchors(FAnchors(0.f,0.f));sl->SetPosition(V(x,y));sl->SetSize(V(width,height));sl->SetZOrder(z);
 Layers.Add(id,w);w->SetVisibility(ESlateVisibility::HitTestInvisible);};
 auto caption=[&](int id,float x,float y,float width,float height,int pt,int face,int align,C col,const S& value,int z){
 auto* t=WidgetTree->ConstructWidget<UTextBlock>();
 t->SetFont(FSlateFontInfo(Faces[face],pt*.75f,FName("Regular")));
 t->SetJustification(align==1?ETextJustify::Center:align==2?ETextJustify::Right:ETextJustify::Left);
 t->SetColorAndOpacity(FSlateColor(col));t->SetRenderTransformPivot(V(align*.5,.5));
 t->SetShadowOffset(V(0,1));t->SetShadowColorAndOpacity(fade(Ink,.6f));
 place(t,id,x,y,width,height,z);Label(id,value);};
 auto image=[&](int id,float x,float y,float w,float h,const TCHAR* key,int z){
 auto* im=WidgetTree->ConstructWidget<UImage>();place(im,id,x,y,w,h,z);ImageAt(id,key);};
 auto button=[&](int id,int code,float x,float y,float w,float h,const TCHAR* normal,const TCHAR* chosen,int z){
 auto* btn=WidgetTree->ConstructWidget<UTideAction>();btn->Code=code;btn->OwnerFlow=Flow;
 place(btn,id,x,y,w,h,z);
 btn->OnClicked.AddDynamic(btn,&UTideAction::ActivateTide);
 btn->OnHovered.AddDynamic(btn,&UTideAction::EnterTide);btn->OnUnhovered.AddDynamic(btn,&UTideAction::LeaveTide);
 VisibleLayer(id,true);btn->SetIsEnabled(code!=1);
 if(code!=1)f.Hits.Add(FTideHit{V(x,y),V(w,h),code});
 StyleAt(id,normal,chosen,false);};
 bool en=f.Opt[19]!=0;
 for(const auto& row:kitRows){
 if(KitPage==8?(row.page!=1||row.id>6):row.page!=KitPage)continue;
 int j=row.id,z=j*4,code=action13(KitPage,j);
 if(row.pt){
 S word=en?eng13(row.page,j,row.word):S(row.word);
 float width=row.w,x=row.x;
 if(KitPage==2){
 if(j==8||j==10||j==12)width=393;
 if(j==32)width=312;
 if(j==39||j==43||j==35)width=68;
 if(j==20||j==22||j==27){width=row.w+42;x-=42*row.align*.5f;}}
 if(KitPage==3&&(j==31||j==32))width=518;
 if(KitPage==5&&j>=16&&j<=35){
 if(j==18||j==23){x=1372;width=335;}else width=645;}
 if(KitPage==6&&j==16){x=400;width=1120;}
 if(KitPage==7&&(j==6||j==7)){x=470;width=980;}
 caption(j,x,row.y,width,row.h,row.pt,row.font,row.align,C::FromSRGBColor(FColor(row.r,row.g,row.b,row.a)),word,z);
 if((KitPage==1&&j==10)||(KitPage==7&&j==9))Layers[j]->SetRenderOpacity(.4f);
 }else if(code>=0){
 const TCHAR* normal=row.asset;const TCHAR* chosen=row.asset;
 if(KitPage==1){normal=TEXT("T_K1_09");chosen=TEXT("T_K1_07");}
 else if(KitPage==3&&j<28){normal=TEXT("T_K3_13");chosen=TEXT("T_K3_10");}
 else if(KitPage==5&&j<=13){normal=TEXT("T_K5_09");chosen=TEXT("T_K5_07");}
 button(j,code,row.x,row.y,row.w,row.h,normal,chosen,z);
 }else image(j,row.x,row.y,row.w,row.h,row.asset,z);
 }
 if(KitPage==8){
 caption(91,120,390,760,68,52,1,0,Snow,en?TEXT("DEVELOPER    /    Ayşe Arucu"):TEXT("GELİŞTİRİCİ    /    Ayşe Arucu"),100);
 const TCHAR* roles[]={TEXT("Oyun Tasarımı"),TEXT("Gameplay Programlama"),TEXT("Level Design"),TEXT("3D Modelleme"),TEXT("UI/UX Tasarımı"),TEXT("Sinematik Tasarım")};
 const TCHAR* rolesEn[]={TEXT("Game Design"),TEXT("Gameplay Programming"),TEXT("Level Design"),TEXT("3D Modeling"),TEXT("UI/UX Design"),TEXT("Cinematic Design")};
 for(int i=0;i<6;i++)caption(92+i,123,481+49*i,750,50,34,0,0,Snow,en?rolesEn[i]:roles[i],101+i);
 caption(98,123,805,850,52,32,1,0,Snow,en?TEXT("Digital Game Design — Graduation Project"):TEXT("Dijital Oyun Tasarımı — Bitirme Projesi"),110);
 caption(99,123,871,920,34,22,0,0,Snow,TEXT("Barlow Condensed © 2017 The Barlow Project Authors   /   SIL Open Font License 1.1"),111);
 caption(100,123,902,920,34,22,0,0,Snow,TEXT("Oswald © 2016 The Oswald Project Authors   /   SIL Open Font License 1.1"),112);
 button(101,6,120,961,260,64,k_Menu_normal,k_Menu_selected,115);caption(102,144,972,204,43,33,1,0,Snow,en?TEXT("Back"):TEXT("Geri"),117);
 }
 if(KitPage==2||KitPage==3){
 bool b=KitPage==3;
 for(int i=0;i<8;i++){
 int id=b?invIds[i]:hudIds[i];auto pos=CastChecked<UCanvasPanelSlot>(Layers[id]->Slot)->GetPosition();
 if(i>=3)image(100+i,pos.X+(b?26:11),pos.Y+(b?26:11),b?167:72,b?167:72,nullptr,id*4+1);
 caption(120+i,pos.X+(b?130:43),pos.Y+(b?178:65),b?76:47,35,b?29:21,1,2,Snow,TEXT(""),id*4+3);
 }}
 if(KitPage==2){
 caption(200,546,123,828,56,38,1,1,Hot,TEXT(""),330);
 caption(201,353,862,1214,65,32,1,1,Snow,TEXT(""),331);
 caption(202,530,723,860,56,31,1,1,Snow,TEXT(""),332);
 caption(203,1105,339,520,57,34,1,2,Snow,TEXT(""),333);
 image(204,750,855,420,5,TEXT("T_K2_37"),335);
 caption(205,420,1007,1080,54,32,1,1,Snow,TEXT(""),338);
 }
 if(KitPage==3){
 for(int i=0;i<3;i++){
 const TCHAR* texts[]={TEXT("Kullan"),TEXT("İncele"),TEXT("Bırak")};
 const TCHAR* eng[]={TEXT("Use"),TEXT("Inspect"),TEXT("Drop")};
 button(80+i,30+i,1230+i*181,771,172,56,k_Panel_normal,k_Panel_selected,300+i*2);
 caption(83+i,1234+i*181,781,164,43,30,1,1,Snow,en?eng[i]:texts[i],301+i*2);}
 }
 if(KitPage==6){
 caption(81,211,806,719,45,31,1,1,Snow,TEXT(""),301);
 caption(82,991,806,719,45,31,1,1,Snow,TEXT(""),302);}
 SyncLayers();
 UE_LOG(LogTemp,Display,TEXT("S12 UMG %d | layers %d | buttons %d"),KitPage,Layers.Num(),f.Hits.Num());
}