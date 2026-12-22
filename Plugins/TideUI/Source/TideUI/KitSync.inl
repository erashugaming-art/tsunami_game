void UTideScreen::SyncLayers(){
 if(!KitPage||!Flow.IsValid()||!Canvas)return;
 auto& f=*Flow.Get();auto* pc=GetOwningPlayer();if(!pc)return;
 APawn* p=pc->GetPawn();if(!p)return;
 bool en=f.Opt[19]!=0;
 float elapsed=float(f.Now-f.Since);
 float pulse=f.Opt[15]?.88f:.78f+.21f*FMath::Sin(float(FMath::Fmod(f.Now,30.))*4.8f);
 if(elapsed<.4f)Canvas->SetRenderOpacity(FMath::SmoothStep(0.f,.21f,elapsed));
 else if(Canvas->GetRenderOpacity()<1.f)Canvas->SetRenderOpacity(1.f);
 auto slot=[&](int id){return CastChecked<UCanvasPanelSlot>(Layers[id]->Slot);};
 auto alpha=[&](int id,float a){if(auto* w=Layers.FindRef(id).Get())if(!FMath::IsNearlyEqual(w->GetRenderOpacity(),a))w->SetRenderOpacity(a);};
 auto size=[&](int id,float w,float h){auto* s=slot(id);if(!s->GetSize().Equals(V(w,h),.05))s->SetSize(V(w,h));};
 auto move=[&](int id,float x,float y){auto* s=slot(id);if(!s->GetPosition().Equals(V(x,y),.05))s->SetPosition(V(x,y));};
 auto highlight=[&](int id,bool selected){
 auto* btn=Cast<UTideAction>(Layers[id].Get());if(!btn)return;
 float hover=btn->IsPressed()?.97f:btn->IsHovered()?1.016f:1.f;
 float old=btn->GetRenderTransform().Scale.X;
 float next=FMath::FInterpTo(old,hover,.04f,10.f);
 if(!FMath::IsNearlyEqual(old,next))btn->SetRenderScale(V(next,next));
 float op=selected||btn->IsHovered()?1.f:.92f;
 if(!btn->GetIsEnabled())op=.55f;
 alpha(id,FMath::FInterpTo(btn->GetRenderOpacity(),op,.04f,12.f));};
 if(KitPage==1||KitPage==8){
 alpha(5,pulse);
 if(KitPage==1){
 int focus=f.Hits.IsValidIndex(f.Focus)?f.Hits[f.Focus].Id:0;
 for(int i=0;i<6;i++){int id=7+2*i;StyleAt(id,TEXT("T_K1_09"),TEXT("T_K1_07"),focus==i);highlight(id,focus==i);}}
 return;}
 if(KitPage==7){
 alpha(5,pulse);
 int sec=int(num(f.Actor(TEXT("ShelterGameState")),TEXT("SecondsLeft"),360));
 S cause=str(p,TEXT("LastCause"));if(sec<=0)cause=en?TEXT("Time ran out"):TEXT("Süre Doldu...");
 if(!en&&cause==TEXT("Injury"))cause=TEXT("Yaralanma");
 Label(6,cause.IsEmpty()?(en?TEXT("Evacuation failed"):TEXT("Tahliye başarısız")):cause);
 Label(7,sec<=0?(en?TEXT("The building flooded."):TEXT("Tsunami apartmanı tamamen bastı.")):(en?TEXT("Survival time    "):TEXT("Hayatta kalma süresi    "))+clock12(360-sec));return;}
 if(KitPage==6){
 bool a=num(p,TEXT("HasShelterKey"))!=0,b=num(p,TEXT("HasRoofKey"))!=0;
 Label(81,a?(en?TEXT("Key acquired"):TEXT("Sığınak anahtarı alındı")):(en?TEXT("Key required"):TEXT("Sığınak anahtarını bul")));
 Label(82,b?(en?TEXT("Key acquired"):TEXT("Teras anahtarı alındı")):(en?TEXT("Key required"):TEXT("Teras anahtarını bul")));
 if(f.RouteFocus>=0)Label(16,f.RouteFocus==0?(a?(en?TEXT("Go to the shelter door"):TEXT("0. kotta sığınak kapısına ulaş")):(en?TEXT("Find the shelter key"):TEXT("Önce sığınak anahtarını al"))):(b?(en?TEXT("Reach the rooftop radio"):TEXT("12. katta teras telsizine ulaş")):(en?TEXT("Find the terrace key"):TEXT("Önce teras anahtarını al"))));
 highlight(8,f.RouteFocus==0);highlight(13,f.RouteFocus==1);return;}
 if(KitPage==5){
 for(int i=0;i<4;i++){StyleAt(7+2*i,TEXT("T_K5_09"),TEXT("T_K5_07"),f.Section==i);highlight(7+2*i,f.Section==i);}
 const TCHAR* optEn[]={TEXT("Resolution"),TEXT("Display mode"),TEXT("Quality"),TEXT("Frame limit"),TEXT("V-Sync"),TEXT("Shadows"),TEXT("Reflections"),TEXT("Motion Blur"),TEXT("Brightness"),TEXT("Master Volume"),TEXT("Mouse Sensitivity"),TEXT("Invert Y"),TEXT("Subtitles"),TEXT("Subtitle Size"),TEXT("HUD Scale"),TEXT("Reduce Flashes"),TEXT("Screen Effects"),TEXT("Bloom"),TEXT("Film Grain"),TEXT("Interface Language")};
 const int ids[]={16,21,26,29,32,35};
 for(int i=0;i<6;i++){
 int n=option13(f.Section,i),id=ids[i];int count=i<2?5:i==5?2:3;
 for(int j=id;j<id+count;j++)VisibleLayer(j,n>=0);
 if(n<0)continue;
 Label(id,en?optEn[n]:n==17?TEXT("Bloom"):n==18?TEXT("Film Greni"):n==19?TEXT("Arayüz dili"):n==7?TEXT("Motion Blur"):settings[n]);
 int v=f.Draft[n];
 if(i<2){
 S s=desc(n,v);
 if(n==19)s=v?TEXT("English"):TEXT("Türkçe");
 if(n==2&&en){const TCHAR* values[]={TEXT("Low"),TEXT("Medium"),TEXT("High"),TEXT("Epic"),TEXT("Cinematic")};s=values[v];}
 Label(id+2,s);
 }else StyleAt(id+1,k_Toggle_off,k_Toggle_on,v!=0);
 }
 return;}
 if(KitPage==4)return;
 bool inv=KitPage==3;
 int selected=inv?f.Selection:FMath::Clamp(int(num(p,TEXT("Slot"),1))-1,0,7);
 const TCHAR* icons[]={nullptr,k_flashlight,k_key_gold,k_key_silver,TEXT("T_K2_04"),k_medkit};
 int count=0;
 for(int i=0;i<8;i++){
 int id=inv?invIds[i]:hudIds[i],v=f.Cells[i],kind=type12(v);
 if(kind)count++;
 int im=i<3?id+1:100+i;
 ImageAt(im,icons[kind]);
 if(inv){StyleAt(id,TEXT("T_K3_13"),TEXT("T_K3_10"),i==selected);highlight(id,i==selected);}
 else ImageAt(id,i==selected?TEXT("T_K2_46"):TEXT("T_K2_49"));
 Label(120+i,v>0?TEXT("×")+val(v):S());
 }
 if(inv){
 int v=f.Cells[selected],kind=type12(v);ImageAt(30,icons[kind]);
 const TCHAR* names[]={TEXT("Empty"),TEXT("Flashlight"),TEXT("Shelter Key"),TEXT("Terrace Key"),TEXT("Note"),TEXT("First Aid Kit")};
 const TCHAR* info[]={TEXT(""),TEXT("Lights dark areas."),TEXT("Unlocks the shelter."),TEXT("Unlocks the rooftop."),TEXT("A clue from the caretaker."),TEXT("Restores health when injured.")};
 Label(31,en?names[kind]:items[kind]);Label(32,en?info[kind]:details[kind]);
 Label(33,v>0?(en?TEXT("Quantity  "):TEXT("Adet  "))+val(v):kind==1?(num(p,TEXT("TorchOn"))?(en?TEXT("On"):TEXT("Açık")):(en?TEXT("Off"):TEXT("Kapalı"))):kind?(en?TEXT("Quest item"):TEXT("Görev eşyası")):TEXT(""));
 VisibleLayer(34,false);VisibleLayer(35,false);Label(36,val(count)+TEXT(" / 8"));
 Layers[30]->SetRenderScale(f.Exam?V(1.22,1.22):V(1,1));
 for(int i=0;i<3;i++){bool allow=i==1?kind!=0:kind==1||v>0;Layers[80+i]->SetIsEnabled(allow);alpha(83+i,allow?1:.38f);}
 return;
 }
 auto* asc=f.Actor(TEXT("Ascent"));
 bool intro=num(asc,TEXT("Opening"))!=0;
 bool finalShot=f.Outcome==2;
 float q=(intro||finalShot)?0.f:f.Quiet;
 for(int i=2;i<=64;i++)if(i!=2&&i!=18&&i!=20&&!(i>=29&&i<=32))alpha(i,(intro||finalShot)?0.f:(i==17||i==19)?1.f:q);
 for(int i=103;i<108;i++)alpha(i,q);
 for(int i=120;i<128;i++)alpha(i,q);
 Label(205,intro&&f.Opt[12]?str(asc,TEXT("Caption")):S());
 for(int i=200;i<=204;i++)VisibleLayer(i,!intro&&!finalShot);
 if(intro||finalShot){for(int i:{2,18,20,29,30,31,32})alpha(i,0);return;}
 int sec=FMath::Clamp(int(num(f.Actor(TEXT("ShelterGameState")),TEXT("SecondsLeft"),360)),0,360);
 Label(20,clock12(sec));alpha(18,sec<=60?pulse:1.f);alpha(20,sec<=60?pulse:1.f);
 int floorIndex=FMath::Clamp(int(num(f.Actor(TEXT("FloorManager")),TEXT("CurrentFloor"),p->GetActorLocation().Z/300.)),0,12);
 Label(22,val(floorIndex)+(en?TEXT(" F"):TEXT(". Kat")));
 move(25,1714,478+(5-floorIndex)*27.5f);
 float water=FMath::Clamp(float(num(f.Actor(TEXT("TsunamiManager")),TEXT("WaterZ"))/3600.),0.f,1.f);
 Label(27,TEXT("%")+val(FMath::RoundToInt(water*100)));
 if(!States.Contains(24)){
 auto* img=CastChecked<UImage>(Layers[24].Get());
 FSlateBrush brush;brush.DrawAs=ESlateBrushDrawType::Image;brush.TintColor=FSlateColor(fade(Blue,.55f));img->SetBrush(brush);States.Add(24,1);}
 size(24,117,water*354);move(24,1715,629-water*354);VisibleLayer(24,water>0);
 if(f.Expanded&&sec>255)Label(203,(en?TEXT("Flood in   "):TEXT("Su baskınına   "))+clock12(sec-255));
 else Label(203,f.Expanded?(en?TEXT("Water height   "):TEXT("Su yüksekliği   "))+S::Printf(TEXT("%.2f m"),water*36.):S());
 float yaw=pc->PlayerCameraManager?pc->PlayerCameraManager->GetCameraRotation().Yaw:pc->GetControlRotation().Yaw;
 int heading=FMath::RoundToInt(yaw/45.f);
 const TCHAR* dirs[]={TEXT("N"),TEXT("NE"),TEXT("E"),TEXT("SE"),TEXT("S"),TEXT("SW"),TEXT("W"),TEXT("NW")};
 const int xs[]={737,946,1140};
 for(int i=0;i<3;i++){Label(14+i,dirs[(heading+7+i)%8]);move(14+i,xs[i]+(heading*45.f-yaw)*4.45f,54);}
 float hp=float(num(p,TEXT("Health"),100)),st=float(num(p,TEXT("Stamina"),100)),ox=float(num(p,TEXT("Oxygen"),100));
 float levels[]={hp,st,ox};
 for(int i=0;i<3;i++){float v=FMath::Clamp(levels[i],0.f,100.f);Label(35+4*i,val(FMath::RoundToInt(v)));size(37+4*i,2.37f*v,11);}
 alpha(2,f.Opt[16]&&(hp<28||ox<18||sec<=10)?pulse:0.f);
 bool prompt=!f.Prompt.IsEmpty()||f.Progress>0;
 for(int i=29;i<=32;i++){VisibleLayer(i,prompt);alpha(i,1);}
 S hint=f.Prompt;hint.RemoveFromStart(TEXT("[E] "));hint.RemoveFromStart(TEXT("E – "));hint.RemoveFromStart(TEXT("E - "));
 Label(32,hint);VisibleLayer(204,f.Progress>0);size(204,420*f.Progress,5);
 Label(200,f.Now<f.AlarmEnd?f.Alert:S());
 Label(201,f.Opt[12]&&!f.Talk.IsEmpty()?f.Speaker+TEXT("    /    ")+f.Talk:S());
 Label(202,f.Now<f.PopupEnd?f.Popup:S());
 TArray<S,TInlineAllocator<4>> lines;
 bool done=f.Now<f.CompletedEnd;
 if(done)lines.Add(f.Completed);
 if(!f.Goal.IsEmpty())lines.AddUnique(f.Goal);
 for(auto& task:f.Tasks)lines.AddUnique(task);
 S brief=str(f.Actor(TEXT("Passage")),TEXT("Brief"));
 if(!brief.IsEmpty()&&num(f.Actor(TEXT("Passage")),TEXT("HintUntil"))<=GetWorld()->GetTimeSeconds())lines.AddUnique(brief);
 for(auto& l:lines)l.ReplaceInline(TEXT("→"),TEXT(">"));
 for(int i=0;i<3;i++){
 VisibleLayer(7+i*2,lines.IsValidIndex(i));VisibleLayer(8+i*2,lines.IsValidIndex(i));
 if(lines.IsValidIndex(i)){ImageAt(7+i*2,i==0&&done?k_Checkbox_checked:k_Checkbox_empty);Label(8+i*2,lines[i]);}}
}