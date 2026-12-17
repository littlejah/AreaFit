//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <Dialogs.hpp>
#include <ExtCtrls.hpp>
#include <ToolWin.hpp>
#include <Graphics.hpp>
#include <ImgList.hpp>
#include "Word_2K_SRVR.h"
#include <OleServer.hpp>
#include <vector>
extern char file_path[512];
extern int run_with_params;
//---------------------------------------------------------------------------
struct draw_point
{
int number;
double x;
double y;
bool active;
double direction;
} ;


class TForm1 : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label1;
    TEdit *Edit1;
    TUpDown *UpDown1;
    TCheckBox *CheckBox1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *xlabel;
    TLabel *Label5;
    TLabel *ylabel;
    TLabel *Label7;
    TOpenDialog *OpenDialog1;
    TSaveDialog *SaveDialog1;
    TEdit *areaedit_curr;
    TLabel *Label4;
    TEdit *areaedit_need;
    TButton *Button1;
    TButton *Button2;
        TLabel *Label6;
        TEdit *direction_angle;
        TUpDown *UpDown2;
        TLabel *Label8;
        TCheckBox *CheckBox2;
        TButton *Button3;
        TEdit *treshold_edti;
        TLabel *Label9;
        TEdit *result_area;
        TLabel *Label10;
        TLabel *Label11;
        TCheckBox *CheckBox3;
        TButton *Button4;
    TButton *Button5;
    TLabel *Label12;
    TCheckBox *CheckBox4;
    TLabel *Label13;
    TLabel *Label14;
    TLabel *Label15;
    TEdit *ecentx;
    TEdit *ecenty;
    TPanel *Panel1;
    TToolBar *ToolBar1;
    TToolButton *ToolButton1;
    TToolButton *ToolButton2;
    TImageList *ImageList1;
    TImage *Image1;
    TImage *Image2;
    TImage *Image3;
    TToolButton *ToolButton3;
    TImage *Image4;
    TToolButton *ToolButton4;
    TLabel *Label16;
    TCheckBox *CheckBox5;
    TLabel *Label17;
    TImage *Image5;
    TToolButton *ToolButton5;
    TImage *Image6;
    TToolButton *ToolButton6;
    TToolButton *ToolButton7;
    TImage *Image7;
    TImage *Image8;
    TToolButton *ToolButton8;
    TStatusBar *StatusBar1;
    TComboBox *ComboBox1;
    TLabel *Label18;
    TButton *Button6;
    TLabel *Label19;
    TCheckBox *CheckBox6;
    TWordDocument *WordDocument;
    TWordApplication *WordApplication;
    TWordFont *WordFont;
    void __fastcall Button1Click(TObject *Sender);
    void __fastcall FormPaint(TObject *Sender);
    void __fastcall UpDown1Click(TObject *Sender, TUDBtnType Button);
    void __fastcall CheckBox1Click(TObject *Sender);
        void __fastcall UpDown2Click(TObject *Sender, TUDBtnType Button);
        void __fastcall Button3Click(TObject *Sender);
        void __fastcall Button2Click(TObject *Sender);


        void __fastcall CheckBox3Click(TObject *Sender);
        void __fastcall Button4Click(TObject *Sender);
    void __fastcall CheckBox2Click(TObject *Sender);
    void __fastcall FormClick(TObject *Sender);
    void __fastcall FormMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall FormMouseMove(TObject *Sender, TShiftState Shift,
          int X, int Y);
    void __fastcall FormMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall Button5Click(TObject *Sender);
    void __fastcall direction_angleExit(TObject *Sender);
    void __fastcall direction_angleEnter(TObject *Sender);
    void __fastcall direction_angleKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
    void __fastcall CheckBox4Click(TObject *Sender);
    void __fastcall ecentxEnter(TObject *Sender);
    void __fastcall ecentxExit(TObject *Sender);
    void __fastcall ecentxKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
    void __fastcall ecentyKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
    void __fastcall ecentyExit(TObject *Sender);
    void __fastcall ecentyEnter(TObject *Sender);
    void __fastcall ToolButton1Click(TObject *Sender);
    void __fastcall ToolButton2Click(TObject *Sender);
    void __fastcall ToolButton3Click(TObject *Sender);
    void __fastcall Panel1MouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall Panel1MouseMove(TObject *Sender, TShiftState Shift,
          int X, int Y);
    void __fastcall Panel1MouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall ToolButton4Click(TObject *Sender);
    void __fastcall areaedit_needEnter(TObject *Sender);
    void __fastcall areaedit_needExit(TObject *Sender);
    void __fastcall areaedit_needKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
    void __fastcall FormMouseWheelDown(TObject *Sender, TShiftState Shift,
          TPoint &MousePos, bool &Handled);
    void __fastcall FormMouseWheelUp(TObject *Sender, TShiftState Shift,
          TPoint &MousePos, bool &Handled);
    void __fastcall ToolButton5Click(TObject *Sender);
    void __fastcall ToolButton6Click(TObject *Sender);
    void __fastcall ToolButton7Click(TObject *Sender);
    void __fastcall ToolButton8Click(TObject *Sender);
    void __fastcall ComboBox1Change(TObject *Sender);
    void __fastcall Button6Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TForm1(TComponent* Owner);
    vector <draw_point> plan_pts;
    void draw_window();
    int point_counter;
    double get_area ();
    void draw_points();
    void draw_active_points();
    void draw_cursor();
    void draw_center();
    void draw_directions();
    bool fit_area();
    void fit_area_scaling();
    void move_active_points(double delta);
    double minx,miny,maxx,maxy,deltax,deltay,scale,centerx,centery,area_source,area_nd;
    void  get_drawing_params();
    void update_directions(double dir);
    int old_drag_x,old_drag_y;
    int find_nearest(int x,int y);
    bool btn_pressed;
    bool load_points (char* filename);
    bool save_points (char* filename);
    int active_point_counter;
    void update_direction_displays();
    void update_x_center();
    void update_y_center();
    int panel_top,panel_left;
    void draw_selection ();
    bool drag_mode,select_mode,edit_mode;
    int start_drag_x,start_drag_y,curr_drag_x,curr_drag_y;
    bool panel_drag;
    bool ticker;
    void apply_selection();
    void draw_edit_points();
    int edit_index;
    void reset_selection();
    double draw_centerx,draw_centery,start_draw_centerx,start_draw_centery;
    bool zoom_mode;
    bool delete_mode;
    bool insert_mode;
    void delete_selection();
    double area_scale;

};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
