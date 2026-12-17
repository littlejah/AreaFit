//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
//---------------------------------------------------------------------------
USEFORM("Unit1.cpp", Form1);
//---------------------------------------------------------------------------
char file_path[512];
int run_with_params=-1;
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR lpszCmdLine, int)
{
    try
    {
         int i=0;
       if(StrLen(lpszCmdLine)!=0)
        { while  (lpszCmdLine[i]!=0)
          { file_path[i]=lpszCmdLine[i];
            i++;

          }
         i++;
         run_with_params=1;
         file_path[i]=0;
         }
        else
        {
         run_with_params=-1;
        }


         Application->Initialize();
         Application->Title = "area_fit";
                 Application->CreateForm(__classid(TForm1), &Form1);
         Application->Run();
    }
    catch (Exception &exception)
    {
         Application->ShowException(&exception);
    }
    catch (...)
    {
         try
         {
             throw Exception("");
         }
         catch (Exception &exception)
         {
             Application->ShowException(&exception);
         }
    }
    return 0;
}
//---------------------------------------------------------------------------
