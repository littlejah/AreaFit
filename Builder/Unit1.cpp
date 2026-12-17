//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <fstream.h>
#include <iostream.h>
#include<iomanip>
#include <stdio.h>
#include <Values.h>
#include <math>
#include <comobj.hpp>
//#include <ofstream.h>
#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
//using namespace std;
TForm1 *Form1;
Graphics::TBitmap *pImageBitmap1= new Graphics::TBitmap();
Graphics::TBitmap *pImageBitmap2= new Graphics::TBitmap();
Graphics::TBitmap *pImageBitmap;

int TForm1::find_nearest(int x,int y)
{
double dist,mindist=MAXFLOAT,pointx,pointy;

int min_index=-1;
for(int i=0;i<point_counter;i++)
{
pointx=260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale);
pointy=260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale);
dist=sqrt((x-pointx)*(x-pointx)+(y-pointy)*(y-pointy));
if(dist<5)
if(dist<mindist)
        {mindist=dist;
         min_index=i;
        }

}
return min_index;
}

void TForm1::update_directions(double dir)
{
for(int i=0;i<point_counter;i++)if(plan_pts[i].active==true)plan_pts[i].direction=dir;

}

bool TForm1::fit_area()
{
double old_area,area,need_area,epsilon,step=1;
need_area=atof(areaedit_need->Text.c_str())/area_scale;
epsilon=atof(treshold_edti->Text.c_str());
area=get_area();
old_area=area;

for(int i=0;i<1000;i++)
{
if(fabs(area-need_area)<epsilon)return true;

if(area-need_area>0) //площадб больше - уменьшаем
{
while (area-need_area>0)
 {move_active_points(step);
  area=get_area();
  if(fabs(area-need_area)<epsilon)return true;
  if(area>old_area)step=-step;//если новая площадь больше меняем направление
  old_area=area;
 }

}
step=step/10;
if(area-need_area<0)  //площадь меньше  -увеличиваем
{
 while (area-need_area<0)
 {move_active_points(step);
  area=get_area();
  if(fabs(area-need_area)<epsilon)return true;
  if(area<old_area)step=-step;//если новая площадь меньше меняем направление
  old_area=area;
 }

}
step=step/10;
}
return false;

}





void TForm1::move_active_points(double delta)
{
double angle;
for(int i=0;i<point_counter;i++)
{
if(plan_pts[i].active==true)
{
 angle=plan_pts[i].direction/180.0f*M_PI;
 plan_pts[i].x=plan_pts[i].x+delta*cos(angle);
 plan_pts[i].y=plan_pts[i].y+delta*sin(angle);

}

}


}

void TForm1::draw_directions()
{
double length=20,arrow=15,heigth=3;
double x0,x1,x2,x3,y0,y1,y2,y3,angle;
//direction_layer->Picture->Assign(NULL);
//direction_layer->Canvas->Brush->Style=bsSolid;
//direction_layer->Transparent=true;
pImageBitmap->Canvas->Pen->Color=clBlue;
//direction_layer->Canvas->Brush->Color=clBlue;
for (int i=0;i<point_counter;i++)
{
if(plan_pts[i].active==true)
 {angle=plan_pts[i].direction/180.0f*M_PI;
  x0=260.0f-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale);
  y0=260.0f+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale);
  x1=x0+length*cos(angle);
  y1=y0-length*sin(angle);
  x2=x0+arrow*cos(angle)-heigth*sin(angle);
  y2=y0-arrow*sin(angle)-heigth*cos(angle);
  x3=x0+arrow*cos(angle)+heigth*sin(angle);
  y3=y0-arrow*sin(angle)+heigth*cos(angle);
  pImageBitmap->Canvas->MoveTo((int)x0,(int)y0);
  pImageBitmap->Canvas->LineTo((int)x1,(int)y1);
  pImageBitmap->Canvas->MoveTo((int)x1,(int)y1);
  pImageBitmap->Canvas->LineTo((int)x2,(int)y2);
  pImageBitmap->Canvas->MoveTo((int)x1,(int)y1);
  pImageBitmap->Canvas->LineTo((int)x3,(int)y3);



 }

}
pImageBitmap->Canvas->Pen->Color=clBlack;
//Form1->Canvas->Draw(280,24,pImageBitmap);

}


void TForm1::draw_cursor()
{
//cursor_layer->Picture->Assign(NULL);
//cursor_layer->Transparent=true;
//cursor_layer->Visible=false;
//pImageBitmap->Canvas->Pen->Color=clWhite;
//for(int i=0;i<point_counter;i++)
//{

//pImageBitmap->Canvas->MoveTo(260-(int)(deltax*scale/2.0f)+(int)((plan_pts[i].x-minx)*scale),255+(int)(deltay*scale/2.0f)-(int)((plan_pts[i].y-miny)*scale));
//pImageBitmap->Canvas->LineTo(260-(int)(deltax*scale/2.0f)+(int)((plan_pts[i].x-minx)*scale),265+(int)(deltay*scale/2.0f)-(int)((plan_pts[i].y-miny)*scale));
//pImageBitmap->Canvas->MoveTo(255-(int)(deltax*scale/2.0f)+(int)((plan_pts[i].x-minx)*scale),260+(int)(deltay*scale/2.0f)-(int)((plan_pts[i].y-miny)*scale));
//pImageBitmap->Canvas->LineTo(265-(int)(deltax*scale/2.0f)+(int)((plan_pts[i].x-minx)*scale),260+(int)(deltay*scale/2.0f)-(int)((plan_pts[i].y-miny)*scale));

//}




pImageBitmap->Canvas->Pen->Color=clRed;
//pImageBitmap->Canvas->Brush->Color=clRed;

int i=atoi(Edit1->Text.c_str());
pImageBitmap->Canvas->MoveTo(260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale),255+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale));
pImageBitmap->Canvas->LineTo(260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale),265+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale));
pImageBitmap->Canvas->MoveTo(255-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale),260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale));
pImageBitmap->Canvas->LineTo(265-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale),260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale));

pImageBitmap->Canvas->Pen->Color=clBlack;

//cursor_layer->Invalidate();
//cursor_layer->Visible=true;
//Form1->Canvas->Draw(280,24,pImageBitmap);
}

void TForm1::draw_active_points()
{

//draw_points();

//pImageBitmap->Picture->Assign(NULL);
pImageBitmap->Canvas->Brush->Style=bsSolid;
//active_layer->Transparent=true;
pImageBitmap->Canvas->Pen->Color=clGreen;
pImageBitmap->Canvas->Brush->Color=clGreen;
for(int i=0;i<point_counter;i++)
{


//Image1->Canvas->Pen->Color=clRed;
if (plan_pts[i].active==true)
{
pImageBitmap->Canvas->Ellipse(260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale)-3,
                        260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale)-3,
                        260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale)+3,
                        260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale)+3
                        ); }


}
pImageBitmap->Canvas->Pen->Color=clBlack;
pImageBitmap->Canvas->Brush->Color=clWhite;
//Form1->Canvas->Draw(280,24,pImageBitmap);
//active_layer->Invalidate();
}


void TForm1::draw_points()
{
TColor old_color;
//Image1->Picture->Assign(NULL);
//old_color=Image1->Canvas->Pen->Color;
//Image1->Canvas->Refresh();
//Image1->Canvas->Brush->Style=bsSolid;
pImageBitmap->Canvas->Pen->Color=clBlack;

//Image1->Canvas->Pen->Color=old_color;

for(int i=0;i<point_counter;i++)
{
pImageBitmap->Canvas->MoveTo(260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale),260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale));
pImageBitmap->Canvas->LineTo(260-(int)(draw_centerx*scale)+(int)((plan_pts[(i+1)%point_counter].x-minx)*scale),260+(int)(draw_centery*scale)-(int)((plan_pts[(i+1)%point_counter].y-miny)*scale));
if(CheckBox4->Checked==true)
 {pImageBitmap->Canvas->Rectangle(
                            260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale)-2,
                            260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale)-2,
                            260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale)+2,
                            260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale)+2
                            );

 }
}
//Form1->Canvas->Draw(280,24,pImageBitmap);
}

void TForm1::draw_edit_points()
{
TColor old_color;
//Image1->Picture->Assign(NULL);
//old_color=Image1->Canvas->Pen->Color;
//Image1->Canvas->Refresh();
//Image1->Canvas->Brush->Style=bsSolid;
pImageBitmap->Canvas->Pen->Color=clBlue;

//Image1->Canvas->Pen->Color=old_color;

for(int i=0;i<point_counter;i++)
{

 pImageBitmap->Canvas->Rectangle(
                            260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale)-2,
                            260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale)-2,
                            260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale)+2,
                            260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale)+2
                            );


}
 pImageBitmap->Canvas->Pen->Color=clBlack;
//Form1->Canvas->Draw(280,24,pImageBitmap);
}



void TForm1::get_drawing_params()
{
minx=MAXFLOAT;maxx=MINFLOAT;
miny=MAXFLOAT;maxy=MINFLOAT;
double centx=0,centy=0;
for(int i=0;i<point_counter;i++)
{
if(plan_pts[i].x<minx)minx=plan_pts[i].x;
if(plan_pts[i].x>maxx)maxx=plan_pts[i].x;
if(plan_pts[i].y<miny)miny=plan_pts[i].y;
if(plan_pts[i].y>maxy)maxy=plan_pts[i].y;
centx=centx+plan_pts[i].x;
centy=centy+plan_pts[i].y;

}
deltax=maxx-minx;deltay=maxy-miny;
scale=min((500.0f/(deltax+40.0f)),(500.0f/(deltay+40.0f)));
//centerx=centx/(double)point_counter;
//centery=centy/(double)point_counter;
centerx=minx+0.5f*deltax;
centery=miny+0.5f*deltay;
draw_centerx=0.5f*deltax;
draw_centery=0.5f*deltay;

}

bool TForm1::save_points(char *filename)
{
ofstream outputfile(filename);
if(outputfile==Null)
 {Form1->Close();
 }
//FILE *fp;
//fp=fopen(filename,"W");
//if(fp==NULL)
//{
//Form1->Close();
//}

char buffer[250];
outputfile<<point_counter<<endl;
//fprintf(fp,"%d/n",point_counter);
for(int i=0;i<point_counter;i++)
{
sprintf(buffer,"%d %.4f %.4f",plan_pts[i].number,plan_pts[i].x,plan_pts[i].y);
//fprintf(fp,"%d %.2f %.2f/n",plan_pts[i].number,plan_pts[i].x,plan_pts[i].y);
outputfile<<buffer<<endl;


}
//fclose(fp);
outputfile.close();
return true;
}




bool TForm1::load_points(char *filename)
{
ifstream inputfile(filename);
if(inputfile==Null)
 {Form1->Close();
 }
inputfile>>point_counter;
//delete plan_pts;
plan_pts.resize(point_counter);

UpDown1->Max=point_counter-1;
for(int i=0; i<point_counter;i++)
{
inputfile>>plan_pts[i].number;
inputfile>>plan_pts[i].x;
inputfile>>plan_pts[i].y;
plan_pts[i].direction=0;
plan_pts[i].active=false;
}
inputfile.close();
double area=get_area();
char bufer[255];
sprintf(bufer,"%.2f",area*area_scale);
area_nd=area;
areaedit_curr->Text=bufer;
areaedit_need->Text=bufer;
sprintf(bufer,"Исходная площадь: %.2f",area*area_scale);
area_source=area;

Label16->Caption=bufer;

get_drawing_params();
//active_layer->Picture->Assign(NULL);
//Image1->Picture->Assign(NULL);
//cursor_layer->Picture->Assign(NULL);
//Form1->Invalidate();
Edit1->Text=0;
return true;
}
double TForm1::get_area()
{
double areasumm=0;
for (int i=0;i<point_counter;i++)
{
 areasumm=areasumm+(plan_pts[i%point_counter].x+plan_pts[(i+1)%point_counter].x)*(plan_pts[i%point_counter].y-plan_pts[(i+1)%point_counter].y);
}
areasumm=fabs(areasumm);
return areasumm/2.0f;
}

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
  plan_pts.resize(1);
  plan_pts[0].x=0;
  plan_pts[0].y=0;
  plan_pts[0].active=0;
  UpDown1->Max=0;
  area_scale=1;
//  cursor_layer->Transparent=true;
  UpDown2->Enabled=false;
  direction_angle->Enabled=false;
  scale=1;
  if (run_with_params==1)
 {

 load_points(file_path);
 // draw_points();
 // draw_cursor();
 draw_window();
  Button4->Visible=true;
  Button5->Visible=true;
  Button1->Visible=false;
  Button2->Visible=true;
  Form1->Caption=file_path;
 }
 else
 {
  Button4->Visible=false;
  Button5->Visible=false;
  Button1->Visible=true;
  Button2->Visible=true;

 }
 active_point_counter=0;
 pImageBitmap1->Width=521;
 pImageBitmap1->Height=521;
  pImageBitmap2->Width=521;
 pImageBitmap2->Height=521;
 ImageList1->Add(Image1->Picture->Bitmap,Image1->Picture->Bitmap);
 ImageList1->Add(Image2->Picture->Bitmap,Image2->Picture->Bitmap);
 ImageList1->Add(Image3->Picture->Bitmap,Image3->Picture->Bitmap);
 ImageList1->Add(Image4->Picture->Bitmap,Image4->Picture->Bitmap);
 ImageList1->Add(Image5->Picture->Bitmap,Image5->Picture->Bitmap);
 ImageList1->Add(Image6->Picture->Bitmap,Image6->Picture->Bitmap);
 ImageList1->Add(Image7->Picture->Bitmap,Image7->Picture->Bitmap);
 ImageList1->Add(Image8->Picture->Bitmap,Image8->Picture->Bitmap);
  insert_mode=false;
  edit_mode=false;
  zoom_mode=false;
  delete_mode=false;
  ComboBox1->ItemIndex=6;



}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button1Click(TObject *Sender)
{
if(OpenDialog1->Execute()==true)
 {
   load_points(OpenDialog1->FileName.c_str());
   //Image1->Picture->Assign(NULL);
   draw_window();
   Form1->Caption=OpenDialog1->FileName;
   char buffer[250] ;
  sprintf(buffer,"%.2f /% ",scale*100);
  StatusBar1->Panels->Items[2]->Text=buffer;
 }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormPaint(TObject *Sender)
{
char bufer[255];
sprintf(bufer,"%.3f",plan_pts[atoi(Edit1->Text.c_str())].x);
xlabel->Caption=bufer;
sprintf(bufer,"%.3f",plan_pts[atoi(Edit1->Text.c_str())].y);
ylabel->Caption=bufer;
CheckBox1->Checked=plan_pts[atoi(Edit1->Text.c_str())].active;
draw_window();
//draw_points();
//draw_cursor();

}
//---------------------------------------------------------------------------
void __fastcall TForm1::UpDown1Click(TObject *Sender, TUDBtnType Button)
{
char bufer[255];
sprintf(bufer,"%.3f",plan_pts[atoi(Edit1->Text.c_str())].x);
xlabel->Caption=bufer;
sprintf(bufer,"%.3f",plan_pts[atoi(Edit1->Text.c_str())].y);
ylabel->Caption=bufer;
CheckBox1->Checked=plan_pts[atoi(Edit1->Text.c_str())].active;
sprintf(bufer,"%.0f",plan_pts[atoi(Edit1->Text.c_str())].direction);
if(plan_pts[atoi(Edit1->Text.c_str())].active==true)direction_angle->Text=bufer;
UpDown2->Enabled=CheckBox1->Checked;
direction_angle->Enabled=CheckBox1->Checked;
draw_window();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::CheckBox1Click(TObject *Sender)
{
 plan_pts[atoi(Edit1->Text.c_str())].active=CheckBox1->Checked;

 UpDown2->Enabled=CheckBox1->Checked;
direction_angle->Enabled=CheckBox1->Checked;
double cur_direct=atof(direction_angle->Text.c_str());
 if(plan_pts[atoi(Edit1->Text.c_str())].active==true)
 {plan_pts[atoi(Edit1->Text.c_str())].direction=cur_direct;
 }
// draw_active_points();
// draw_directions();
draw_window();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::UpDown2Click(TObject *Sender, TUDBtnType Button)
{
update_direction_displays();

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
int apoint_ctr=0;
for(int i=0;i<point_counter;i++)
{
 if(plan_pts[i].active==true)apoint_ctr++;
}

//move_active_points(-1);
//active_layer->Picture->Assign(NULL);
//Image1->Picture->Assign(NULL);
//cursor_layer->Picture->Assign(NULL);
if(CheckBox3->Checked==false)
 { if(apoint_ctr!=0)fit_area();
 }
else
{

fit_area_scaling();
//draw_center();
}

double area=get_area();
char buffer[255];
sprintf(buffer,"%.2f",area*area_scale);
result_area->Text=buffer;
//draw_points();
draw_window();

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
if(SaveDialog1->Execute()==true)
 {
   save_points(SaveDialog1->FileName.c_str());

 }
}
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox3Click(TObject *Sender)
{
if(CheckBox3->Checked==true)
{get_drawing_params();
 CheckBox1->Visible=false;
 CheckBox2->Visible=false;
 Label1->Visible=false;
 Label2->Visible=false;
 Label3->Visible=false;
 Label5->Visible=false;
 Label6->Visible=false;
 Label8->Visible=false;
 xlabel->Visible=false;
 ylabel->Visible=false;
 Edit1->Visible=false;
 UpDown1->Visible=false;
 UpDown2->Visible=false;
 direction_angle->Visible=false;

 Label13->Visible=true;
 Label14->Visible=true;
 Label15->Visible=true;
 ecentx->Visible=true;
 ecenty->Visible=true;
 char buffer[250];
 sprintf(buffer,"%0.4f",centerx);
 ecentx->Text=buffer;
 sprintf(buffer,"%0.4f",centery);
 ecenty->Text=buffer;
}
else
{
 CheckBox1->Visible=true;
 CheckBox2->Visible=true;
 Label1->Visible=true;
 Label2->Visible=true;
 Label3->Visible=true;
 Label5->Visible=true;
 Label6->Visible=true;
 Label8->Visible=true;
 xlabel->Visible=true;
 ylabel->Visible=true;
 Edit1->Visible=true;
 UpDown1->Visible=true;
 UpDown2->Visible=true;
 direction_angle->Visible=true;

 Label13->Visible=false;
 Label14->Visible=false;
 Label15->Visible=false;
 ecentx->Visible=false;
 ecenty->Visible=false;
}
draw_window();


}
//---------------------------------------------------------------------------
void TForm1::draw_center()
{
int x0=260.0f-(int)(draw_centerx*scale)+(int)((centerx-minx)*scale);
int y0=260.0f+(int)(draw_centery*scale)-(int)((centery-miny)*scale);
TColor old_color=pImageBitmap->Canvas->Pen->Color;
pImageBitmap->Canvas->Pen->Color=clRed;
pImageBitmap->Canvas->MoveTo(x0-10,y0);
pImageBitmap->Canvas->LineTo(x0+10,y0);
pImageBitmap->Canvas->MoveTo(x0,y0-10);
pImageBitmap->Canvas->LineTo(x0,y0+10);
pImageBitmap->Canvas->Pen->Color=old_color;

//Image1->Invalidate();
}
void TForm1::draw_window()
{
//pImageBitmap->Assign(NULL);
if(ticker==true){pImageBitmap=pImageBitmap1;}
else{pImageBitmap=pImageBitmap2;}
ticker=!ticker;
pImageBitmap->Canvas->Brush->Style=bsSolid;
pImageBitmap->Canvas->Brush->Color=clWhite;
pImageBitmap->Canvas->Pen->Color=clWhite;
pImageBitmap->Canvas->Rectangle(0,0,521,521);
pImageBitmap->Canvas->Pen->Color=clBlack;

draw_points();
if(edit_mode==false&&insert_mode==false&&delete_mode==false)
if(CheckBox3->Checked==false)
{
draw_active_points();
draw_cursor();
draw_directions();
}
if(CheckBox3->Checked==true)
{
draw_center();
}
if(ToolButton2->Down==true||ToolButton3->Down==true||delete_mode==true)
{
if (drag_mode==true)
 {
  draw_selection();
 }
}

if(edit_mode==true||insert_mode==true||delete_mode==true)
{
 draw_edit_points();
}
Form1->Canvas->Draw(280,24,pImageBitmap);
//Form1->Caption=active_point_counter;

}
void TForm1::fit_area_scaling()
{
double old_area,area,need_area,epsilon;
need_area=atof(areaedit_need->Text.c_str())/area_scale;
area=get_area();
double scale_factor=sqrt(need_area/area);
for(int i=0;i<point_counter;i++)
{
plan_pts[i].x=plan_pts[i].x-centerx;//центрирование
plan_pts[i].y=plan_pts[i].y-centery;
plan_pts[i].x=plan_pts[i].x*scale_factor;//масштабирование
plan_pts[i].y=plan_pts[i].y*scale_factor;
plan_pts[i].x=plan_pts[i].x+centerx; //смещение относительно центра
plan_pts[i].y=plan_pts[i].y+centery;
}


}

void __fastcall TForm1::Button4Click(TObject *Sender)
{
 if (run_with_params==1)
 {
  save_points(file_path);
  Form1->Close();
 }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox2Click(TObject *Sender)
{
double cur_direct=atof(direction_angle->Text.c_str());
if(CheckBox2->Checked==true)
{
 for(int i=0;i<point_counter;i++)
 {
  if(plan_pts[i].active==true)
   { plan_pts[i].direction=cur_direct;
   }
 }

}

draw_window();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormClick(TObject *Sender)
{
int index_point=find_nearest(old_drag_x,old_drag_y);
int i=atoi(Edit1->Text.c_str());
if(edit_mode==false&&delete_mode==false&&insert_mode==false)
if(index_point!=-1)
 { if(index_point!=i)
     {Edit1->Text=index_point;
      CheckBox1->Checked=plan_pts[index_point].active;
      UpDown2->Enabled=CheckBox1->Checked;
      if(CheckBox1->Checked==true)
       {
       char buffer[20];
       sprintf(buffer,"%0.f",plan_pts[index_point].direction);
       direction_angle->Text=buffer;
       }
      ToolButton1->Down=true;
      StatusBar1->Panels->Items[0]->Text="Рабочий режим";
      ToolButton2->Down=false;
      ToolButton3->Down=false;
      select_mode=false;

//      draw_cursor();
    }
   else
    {
    plan_pts[i].active=!plan_pts[i].active;
    CheckBox1->Checked=plan_pts[i].active;
    UpDown2->Enabled=CheckBox1->Checked;
    direction_angle->Enabled=CheckBox1->Checked;
    plan_pts[i].direction=atof(direction_angle->Text.c_str());

//    draw_active_points();
//    draw_cursor();
//    draw_directions();

    }
draw_window();
 }

if(edit_mode==false&&delete_mode==true&&insert_mode==false)
if(index_point!=-1)
  {
   plan_pts.erase(plan_pts.begin()+index_point);
   draw_window();
   point_counter--;
   return;


  }

if(edit_mode==false&&delete_mode==false&&insert_mode==true)
{
// режим вставки
double dist,dist1,mindist=MAXFLOAT,pointx1,pointy1,pointx2,pointy2;
double a1,b1,a2,b2,xt,yt,yt1,x3,y3;
double x_min,x_max,y_min,y_max;
int min_index=-1;
x3=(old_drag_x-260+(int)(draw_centerx*scale))/scale+minx;
y3=-(old_drag_y-260-(int)(draw_centery*scale))/scale+miny;
//опледеляем ближайшую к клику точки
for(int i=0;i<point_counter;i++)
{
pointx1=plan_pts[i].x;
pointy1=plan_pts[i].y;
pointx2=plan_pts[(i+1)%point_counter].x;
pointy2=plan_pts[(i+1)%point_counter].y;

if(pointx1>pointx2){x_min=pointx2;x_max=pointx1;}
if(pointx1<pointx2){x_min=pointx1;x_max=pointx2;}
if(pointy1>pointy2){y_min=pointy2;y_max=pointy1;}
if(pointy1<pointy2){y_min=pointy1;y_max=pointy2;}


if((pointx1-pointx2!=0)&&(pointy1-pointy2!=0))
{
    a1=(pointy1-pointy2)/(pointx1-pointx2);
    b1=pointy1-a1*pointx1;
    a2=-1.0f/a1;
    b2=y3-a2*x3;

    xt=(b2-b1)/(a1-a2);
    yt=a2*xt+b2;
    yt1=a1*xt+b1;
    dist=sqrt((x3-xt)*(x3-xt)+(y3-yt)*(y3-yt));
        if(x3>x_min&&x3<x_max&&y3>y_min&&y3<y_max)
           {
            if(dist<mindist)
                {mindist=dist;
                 min_index=i;
            }


}
if(pointx1-pointx2==0)
 { if((old_drag_y>pointy1&&old_drag_y<pointy2)
      ||(old_drag_y<pointy1&&old_drag_y>pointy2))
      dist=fabs(old_drag_y-pointy1);
       if(dist<mindist)
                {mindist=dist;
                 min_index=i;
                 }
 }
if(pointy1-pointy2==0)
 { if((old_drag_x>pointx1&&old_drag_x<pointx2)
      ||(old_drag_x<pointx1&&old_drag_x>pointx2))
      dist=fabs(old_drag_x-pointx1);
       if(dist<mindist)
                {mindist=dist;
                 min_index=i;
                 }
 }



}




}



draw_point temp;
temp.x=(old_drag_x-260+(int)(draw_centerx*scale))/scale+minx;
temp.y=-(old_drag_y-260-(int)(draw_centery*scale))/scale+miny;
temp.active=false;
temp.direction=0;
if(mindist<2)
{
plan_pts.insert(plan_pts.begin()+(min_index+1)%point_counter,temp);
point_counter++;
}

draw_window();
return;




}

}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormMouseDown(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
start_draw_centerx=(X-540+(int)(draw_centerx*scale))/scale+minx;
start_draw_centery=-(Y-284-(int)(draw_centery*scale))/scale+miny;
old_drag_x=X-280;old_drag_y=Y-24;
start_drag_x=X-280;start_drag_y=Y-24;
edit_index=find_nearest(old_drag_x,old_drag_y);
if(ToolButton2->Down==true||ToolButton3->Down==true||delete_mode==true)drag_mode=true;
btn_pressed=true;


}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormMouseMove(TObject *Sender, TShiftState Shift,
      int X, int Y)
{
Form1->Cursor=crDefault;
char buffer[250] ;
if(X>240&&X<240+521&&Y>24&&Y<24+521)
 {
 if(insert_mode==true||delete_mode==true||edit_mode==true)
  {
  Form1->Cursor=crCross;
  }
  sprintf(buffer,"%.2f  %.2f",(X-540+(int)(draw_centerx*scale))/scale+minx,-(Y-284-(int)(draw_centery*scale))/scale+miny);
  StatusBar1->Panels->Items[1]->Text=buffer;
 
  sprintf(buffer,"%.2f /% ",scale*100);
  StatusBar1->Panels->Items[2]->Text=buffer;
 }


 double cur_direct;
 double radius=20,rdd,cosa;
 int pointx,pointy;
 double area;
 //char buffer[250] ;
 int i=atoi(Edit1->Text.c_str());
 pointx=260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale);
 pointy=260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale);
 cur_direct=atof(direction_angle->Text.c_str());


if(edit_mode==false&&zoom_mode==false)
 if(X>280&&Y>24)
 if(btn_pressed==true&&drag_mode==false)
  if(plan_pts[atoi(Edit1->Text.c_str())].active==true)
  {
   pointx=260-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale);
   pointy=260+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale);
   cur_direct=atof(direction_angle->Text.c_str());
   rdd=sqrt((pointx-(X-280))*(pointx-(X-280))+(pointy-(Y-24))*(pointy-(Y-24)));

   if( rdd<radius)
   {
     cosa=((double)((X-280)-pointx))/rdd;
     cur_direct=acos(cosa)/M_PI*180;
      if((Y-24)>pointy)cur_direct=-cur_direct;

       sprintf(buffer,"%.2f",cur_direct);
       plan_pts[atoi(Edit1->Text.c_str())].direction=cur_direct;
       direction_angle->Text=buffer;
    //  old_drag_x=X;old_drag_y=Y;
  //     sprintf(buffer,"%.d %d",X,Y);
  //     Form1->Caption=buffer;
      if(CheckBox2->Checked==true)update_directions(cur_direct);
      ToolButton1->Down=true;
 ToolButton2->Down=false;
 ToolButton3->Down=false;
//ToolButton4->Down=false;
      draw_window();
      return;
    }
  }
 if(edit_mode==false&&zoom_mode==false)
 if(btn_pressed==true&&drag_mode==false)
 if(CheckBox3->Checked==true)
 {
  int x0=260.0f-(int)(draw_centerx*scale)+(int)((centerx-minx)*scale);
  int y0=260.0f+(int)(draw_centery*scale)-(int)((centery-miny)*scale);
  rdd=sqrt((x0-(X-280))*(x0-(X-280))+(y0-(Y-24))*(y0-(Y-24)));
  if (rdd<20)
   {
     centerx=(X-540+(int)(draw_centerx*scale))/scale+minx;
     centery=-(Y-284-(int)(draw_centery*scale))/scale+miny;
     sprintf(buffer,"%.4f",centerx);
     ecentx->Text=buffer;
     sprintf(buffer,"%.4f",centery);
     ecenty->Text=buffer;
     draw_window();
     return;
   }
  }
 if(edit_mode==false&&zoom_mode==false)
 if(X>280&&Y>24)
 if(btn_pressed==true)
 if(ToolButton2->Down==true||ToolButton3->Down==true||delete_mode==true)
 {
  curr_drag_x=X-280;
  curr_drag_y=Y-24;
  draw_window();
  return;
 }

if(edit_mode==true)
  if(btn_pressed==true)
 { if(edit_index!=-1)
    {
     double tempx=plan_pts[edit_index].x;
     double tempy=plan_pts[edit_index].y;


    // double tempx
     plan_pts[edit_index].x=(X-540+(int)(draw_centerx*scale))/scale+minx;
     plan_pts[edit_index].y=-(Y-284-(int)(draw_centery*scale))/scale+miny;
     draw_window();

if(CheckBox5->Checked==true)
 {
     area_nd=atof(areaedit_need->Text.c_str())/area_scale;
     area=get_area();
     if(area_nd>area_source)
      {if(area>area_nd)
        { plan_pts[edit_index].x=tempx;
          plan_pts[edit_index].y=tempy;
          area=get_area();
          sprintf(buffer,"%.2f",area*area_scale);
          areaedit_curr->Text=buffer;
      //    draw_window();
          return;
        }
      }
     if(area_nd<area_source)
      {if(area<area_nd)
        { plan_pts[edit_index].x=tempx;
          plan_pts[edit_index].y=tempy;
          area=get_area();
          sprintf(buffer,"%.2f",area*area_scale);
          areaedit_curr->Text=buffer;
         // draw_window();
          return;
        }
      }
  }
     area=get_area();
     sprintf(buffer,"%.2f",area*area_scale);
     areaedit_curr->Text=buffer;
     draw_window();
     return;

    }

 }

if(btn_pressed==true&&zoom_mode==true)
{

double cur_centerx=(X-540+(int)(draw_centerx*scale))/scale+minx;
double cur_centery=-(Y-284-(int)(draw_centery*scale))/scale+miny;

draw_centerx=draw_centerx+(start_draw_centerx-cur_centerx);
draw_centery=draw_centery+(start_draw_centery-cur_centery);
draw_window();
return;




}


}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
 btn_pressed=false;
 drag_mode=false ;
 if(ToolButton2->Down==true||ToolButton3->Down==true)
 {curr_drag_x=X-280;
  curr_drag_y=Y-24;
  apply_selection();
 }
 if (delete_mode==true)
  {curr_drag_x=X-280;
   curr_drag_y=Y-24;
   delete_selection();
  }
 draw_window();
if (CheckBox6->Checked==true)
{
int curr_idx=atoi(Edit1->Text.c_str());
int curr_idx1=(curr_idx+1)%point_counter;
int curr_idx2=curr_idx-1;
if(curr_idx2<0)curr_idx2=point_counter-1;

if(plan_pts[curr_idx].active==true)
 {
   double dir1=sqrt((plan_pts[curr_idx].x-plan_pts[curr_idx1].x)*(plan_pts[curr_idx].x-plan_pts[curr_idx1].x)+(plan_pts[curr_idx].y-plan_pts[curr_idx1].y)*(plan_pts[curr_idx].y-plan_pts[curr_idx1].y));
   double dir2=sqrt((plan_pts[curr_idx].x-plan_pts[curr_idx2].x)*(plan_pts[curr_idx].x-plan_pts[curr_idx2].x)+(plan_pts[curr_idx].y-plan_pts[curr_idx2].y)*(plan_pts[curr_idx].y-plan_pts[curr_idx2].y));
   double cosa1=(plan_pts[curr_idx1].x-plan_pts[curr_idx].x)/dir1;
   double cosa2=(plan_pts[curr_idx2].x-plan_pts[curr_idx].x)/dir2;
   double ang1=acos(cosa1)/M_PI*180;
   if(plan_pts[curr_idx].y>plan_pts[curr_idx1].y)ang1=-ang1;
   double ang2=acos(cosa2)/M_PI*180;
   double temp_ang;
   if(plan_pts[curr_idx].y>plan_pts[curr_idx2].y)ang2=-ang2;
   if(fabs(ang1-plan_pts[curr_idx].direction)<=fabs(ang2-plan_pts[curr_idx].direction))temp_ang=ang1;
   else if(fabs(ang1-plan_pts[curr_idx].direction)>=fabs(ang2-plan_pts[curr_idx].direction))temp_ang=ang2;
   else if(fabs(ang1-180-plan_pts[curr_idx].direction)<=fabs(ang2-180-plan_pts[curr_idx].direction))temp_ang=ang1-180;
   else if(fabs(ang1-180-plan_pts[curr_idx].direction)>=fabs(ang2-180-plan_pts[curr_idx].direction))temp_ang=ang2-180;
   char buffer[7];
   plan_pts[curr_idx].direction=temp_ang;
   sprintf(buffer,"%.2f",plan_pts[curr_idx].direction);
   direction_angle->Text=buffer;
   draw_window();




 }

}

old_drag_x=X-280;old_drag_y=Y-24;
double ar=get_area();
char buffer[20];
sprintf(buffer,"%.2f",ar*area_scale);
areaedit_curr->Text=buffer;


}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button5Click(TObject *Sender)
{
Form1->Close();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::direction_angleExit(TObject *Sender)
{
update_direction_displays();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::direction_angleEnter(TObject *Sender)
{
update_direction_displays();
}
//---------------------------------------------------------------------------

void TForm1::update_direction_displays()
{
 int cur_point_number=atoi(Edit1->Text.c_str());
double cur_direct=atof(direction_angle->Text.c_str());
if(CheckBox2->Checked==false)
{ if(plan_pts[cur_point_number].active==true)
         {plan_pts[cur_point_number].direction=cur_direct;
         }

}
else
{
for(int i=0;i<point_counter;i++)
 {
  if(plan_pts[i].active==true)
   { plan_pts[i].direction=cur_direct;
   }
 }
}
draw_window();
}
void __fastcall TForm1::direction_angleKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
   if(Key==VK_RETURN)update_direction_displays();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox4Click(TObject *Sender)
{
draw_window();
}
//---------------------------------------------------------------------------
void TForm1::update_x_center()
{
centerx=atof(ecentx->Text.c_str());
draw_window();

}

void TForm1::update_y_center()
{
centery=atof(ecenty->Text.c_str());
draw_window();
}
void __fastcall TForm1::ecentxEnter(TObject *Sender)
{
update_x_center();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ecentxExit(TObject *Sender)
{
update_x_center();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ecentxKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
 if(Key==VK_RETURN)update_x_center();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ecentyKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
  if(Key==VK_RETURN)update_y_center();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ecentyExit(TObject *Sender)
{
 update_y_center();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ecentyEnter(TObject *Sender)
{
update_y_center();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton1Click(TObject *Sender)
{
ToolButton1->Down=true;
ToolButton2->Down=false;
ToolButton3->Down=false;
ToolButton4->Down=false;
ToolButton5->Down=false;
ToolButton6->Down=false;
ToolButton7->Down=false;
insert_mode=false;

delete_mode=false;

zoom_mode=false;
drag_mode=false;
edit_mode=false;
reset_selection();
StatusBar1->Panels->Items[0]->Text="Рабочий режим";
//StatusBar1->Panels[0]=temppanel;
draw_window();

}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton2Click(TObject *Sender)
{
ToolButton1->Down=false;
ToolButton2->Down=true;
ToolButton3->Down=false;
ToolButton4->Down=false;
ToolButton5->Down=false;
ToolButton6->Down=false;
ToolButton7->Down=false;
insert_mode=false;

delete_mode=false;

zoom_mode=false;


drag_mode=true;
select_mode=true;
edit_mode=false;
reset_selection();
StatusBar1->Panels->Items[0]->Text="Активирование группы вершин";
draw_window();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton3Click(TObject *Sender)
{
ToolButton1->Down=false;
ToolButton2->Down=false;
ToolButton3->Down=true;
ToolButton4->Down=false;
ToolButton5->Down=false;
ToolButton6->Down=false;
ToolButton7->Down=false;
insert_mode=false;

delete_mode=false;

zoom_mode=false;

drag_mode=true;
select_mode=false;
edit_mode=false;
reset_selection();
draw_window();
StatusBar1->Panels->Items[0]->Text="Деактивирование группы вершин";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
panel_top=Y;panel_left=X;
panel_drag=true;

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseMove(TObject *Sender, TShiftState Shift,
      int X, int Y)
{
if(panel_drag==true)
{Panel1->Top=Panel1->Top-panel_top+Y;

 Panel1->Left=Panel1->Left-panel_left+X;
}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
 panel_drag=false ;
}
//---------------------------------------------------------------------------
void TForm1::draw_selection()
{
pImageBitmap->Canvas->Pen->Style=psDash;
pImageBitmap->Canvas->Brush->Style=bsClear;
pImageBitmap->Canvas->Rectangle(start_drag_x,start_drag_y,curr_drag_x,curr_drag_y);

pImageBitmap->Canvas->Pen->Style=psSolid;
pImageBitmap->Canvas->Brush->Style=bsSolid;

}
void TForm1::apply_selection()
{
int xmax,xmin,ymax,ymin;
if(start_drag_x>curr_drag_x)
{
xmax=start_drag_x;xmin=curr_drag_x;
}
else
{
xmax=curr_drag_x;xmin=start_drag_x;
}

if(start_drag_y>curr_drag_y)
{
ymax=start_drag_y;ymin=curr_drag_y;
}
else
{
ymax=curr_drag_y;ymin=start_drag_y;
}

for(int i=0;i<point_counter;i++)
{
int x_coor=260.0f-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale);
int y_coor=260.0f+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale);
if(x_coor>xmin)
  if(x_coor<xmax)
  if(y_coor>ymin)
  if(y_coor<ymax)
{

   plan_pts[i].active=select_mode;
  if(atoi(Edit1->Text.c_str())==i)CheckBox1->Checked=select_mode;

}


}





}



void __fastcall TForm1::ToolButton4Click(TObject *Sender)
{
ToolButton1->Down=false;
ToolButton2->Down=false;
ToolButton3->Down=false;
ToolButton4->Down=true;
ToolButton5->Down=false;
ToolButton6->Down=false;
ToolButton7->Down=false;
insert_mode=false;
delete_mode=false;
zoom_mode=false;
edit_mode=true;
drag_mode=false;
select_mode=false;
StatusBar1->Panels->Items[0]->Text="Редактирование вершин";
reset_selection();
draw_window();
}
//---------------------------------------------------------------------------
void TForm1::reset_selection()
{
start_drag_x=0;
start_drag_y=0;
curr_drag_x=0;
curr_drag_y=0;


}
void __fastcall TForm1::areaedit_needEnter(TObject *Sender)
{
area_nd=atof(areaedit_need->Text.c_str())/area_scale;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::areaedit_needExit(TObject *Sender)
{
 area_nd=atof(areaedit_need->Text.c_str())/area_scale;
}

//---------------------------------------------------------------------------

void __fastcall TForm1::areaedit_needKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
 if(Key==VK_RETURN)area_nd=atof(areaedit_need->Text.c_str())/area_scale;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::FormMouseWheelDown(TObject *Sender,
      TShiftState Shift, TPoint &MousePos, bool &Handled)
{
if(zoom_mode==true)
{scale=scale+0.1;
char buffer[250] ;
 sprintf(buffer,"%.2f /% ",scale*100);
  StatusBar1->Panels->Items[2]->Text=buffer;
draw_window();
}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormMouseWheelUp(TObject *Sender,
      TShiftState Shift, TPoint &MousePos, bool &Handled)
{
if(zoom_mode==true)
{
if(scale>0.1)scale=scale-0.1;
if(scale>0.01)scale=scale-0.01;
if(scale>0.001)scale=scale-0.01;
char buffer[250] ;
  sprintf(buffer,"%.2f /% ",scale*100);
  StatusBar1->Panels->Items[2]->Text=buffer;
draw_window();
}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton5Click(TObject *Sender)
{
ToolButton1->Down=false;
ToolButton2->Down=false;
ToolButton3->Down=false;
ToolButton4->Down=false;
ToolButton5->Down=true;
ToolButton6->Down=false;
ToolButton7->Down=false;
insert_mode=false;
delete_mode=false;
zoom_mode=true;
drag_mode=false;
edit_mode=false;

reset_selection();
draw_window();
StatusBar1->Panels->Items[0]->Text="Увеличение и перемещение плана";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton6Click(TObject *Sender)
{
ToolButton1->Down=false;
ToolButton2->Down=false;
ToolButton3->Down=false;
ToolButton4->Down=false;
ToolButton5->Down=false;
ToolButton6->Down=true;
ToolButton7->Down=false;
insert_mode=false;
delete_mode=true;
zoom_mode=false;
drag_mode=false;
edit_mode=false;
draw_window();
StatusBar1->Panels->Items[0]->Text="Удаление вершин";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton7Click(TObject *Sender)
{
ToolButton1->Down=false;
ToolButton2->Down=false;
ToolButton3->Down=false;
ToolButton4->Down=false;
ToolButton5->Down=false;
ToolButton6->Down=false;
ToolButton7->Down=true;
insert_mode=true;
delete_mode=false;
zoom_mode=false;
drag_mode=false;
edit_mode=false;
StatusBar1->Panels->Items[0]->Text="Вставка вершин";
draw_window();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ToolButton8Click(TObject *Sender)
{
get_drawing_params();
draw_window();
}
//---------------------------------------------------------------------------
void TForm1::delete_selection()
{
int xmax,xmin,ymax,ymin;
if(start_drag_x>curr_drag_x)
{
xmax=start_drag_x;xmin=curr_drag_x;
}
else
{
xmax=curr_drag_x;xmin=start_drag_x;
}

if(start_drag_y>curr_drag_y)
{
ymax=start_drag_y;ymin=curr_drag_y;
}
else
{
ymax=curr_drag_y;ymin=start_drag_y;
}

for(int i=0;i<plan_pts.size();i++)
{
int x_coor=260.0f-(int)(draw_centerx*scale)+(int)((plan_pts[i].x-minx)*scale);
int y_coor=260.0f+(int)(draw_centery*scale)-(int)((plan_pts[i].y-miny)*scale);
if(x_coor>xmin)
  if(x_coor<xmax)
  if(y_coor>ymin)
  if(y_coor<ymax)

{
plan_pts.erase(plan_pts.begin()+i);
delete_selection();

}
point_counter=plan_pts.size();

}





}


void __fastcall TForm1::ComboBox1Change(TObject *Sender)
{
switch (ComboBox1->ItemIndex)
{
 case 0: {area_scale=0.001f*0.001f;break;}
 case 1: {area_scale=0.01f*0.01f;break;}
 case 2: {area_scale=0.05f*0.05f;break;}
 case 3: {area_scale=0.1f*0.1f;break;}
 case 4: {area_scale=0.2f*0.2f;break;}
 case 5: {area_scale=0.5f*0.5f;break;}
 case 6: {area_scale=1.0f*1.0f;break;}
 case 7: {area_scale=2.0f*2.0f;break;}
 case 8: {area_scale=5.0f*5.0f;break;}
 case 9: {area_scale=10.0f*10.0f;break;}
 case 10: {area_scale=25.0f*25.0f;break;}
 }
char bufer[200];
double area=get_area();
sprintf(bufer,"%.2f",area*area_scale);
areaedit_curr->Text=bufer;
sprintf(bufer,"%.2f",area_nd*area_scale);
areaedit_need->Text=bufer;
sprintf(bufer,"Исходная площадь: %.2f",area*area_scale);
area_source=area;

Label16->Caption=bufer;
 
}
//---------------------------------------------------------------------------
double TForm1::get_len(draw_point first,draw_point second)
{
 double distance=sqrt((first.x-second.x)*(first.x-second.x)+(first.y-second.y)*(first.y-second.y));
 return distance;
}
double TForm1::get_dirangle(draw_point first,draw_point second)
{
 double distance=sqrt((first.x-second.x)*(first.x-second.x)+(first.y-second.y)*(first.y-second.y));
 double dx=second.x-first.x ;
 double dy=second.y-first.y;

 double angle=acos(dx/distance);
 //if (dx>0&&dy>0)angle=M_PI/2-angle;
 if (dx<0&&dy>0)angle=5*M_PI/2-angle;
 if (dx<0&&dy<0)angle=M_PI/2+angle ;
 if (dx>0&&dy<0)angle=M_PI/2+angle ;
 if (dx>0&&dy>0)angle=M_PI/2-angle ;
 double grad_angle=angle*180/M_PI;

 return grad_angle;
}
void angle2dms(double angle,char *buffer)
{
int d=angle;
angle=(angle-(double)d)*60;
int m=angle;
angle=(angle-(double)m)*60;
double s=angle;

sprintf (buffer,"%d\xB0%d\'%.2f\"",d,m,s) ;


}
void __fastcall TForm1::Button6Click(TObject *Sender)
{
 Variant V;

     V = CreateOleObject("Word.Basic");
     V.Exec(Procedure("AppShow"));
     V.Exec(Procedure("FileNew") << "Normal");
     V.Exec(Procedure("Insert") << "№ Точки \t Координата X\t Координата Y\n");

     char buffer[250];
     char ab[15];


for(int i=0;i<point_counter;i++)
{
sprintf(buffer,"%d \t %.2f \t %.2f\n",i+1,plan_pts[i].y,plan_pts[i].x);

 V.Exec(Procedure("Insert") << buffer);


}
V.Exec(Procedure("Insert") << "\n\n\n\n\n");
V.Exec(Procedure("Insert") << "от Точки\t до Точки \t Рассояние\t Дирекционный угол\n");

for(int i=0;i<point_counter-1;i++)
{
angle2dms(get_dirangle(plan_pts[i],plan_pts[i+1]),ab);
sprintf(buffer,"%d \t  %d \t  %.2f \t  %s \n",i+1,i+2,get_len(plan_pts[i],plan_pts[i+1]),ab);

 V.Exec(Procedure("Insert") << buffer);
  

}
angle2dms(get_dirangle(plan_pts[point_counter-1],plan_pts[0]),ab);
sprintf(buffer,"%d \t  %d \t  %.2f \t  %s \n",point_counter-1,1,get_len(plan_pts[point_counter-1],plan_pts[0]),ab);

V.Exec(Procedure("Insert") << buffer);

}
//---------------------------------------------------------------------------

