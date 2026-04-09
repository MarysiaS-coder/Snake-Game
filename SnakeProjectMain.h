/***************************************************************
 * Name:      SnakeProjectMain.h
 * Purpose:   Defines Application Frame
 * Author:     ()
 * Created:   2024-05-21
 * Copyright:  ()
 * License:
 **************************************************************/

#ifndef SNAKEPROJECTMAIN_H
#define SNAKEPROJECTMAIN_H
#include <vector>
#include "snake.h"
#include <conio.h>
//(*Headers(SnakeProjectDialog)
#include <wx/dialog.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/statbmp.h>
//*)

class SnakeProjectDialog: public wxDialog
{
    public:

        SnakeProjectDialog(wxWindow* parent,wxWindowID id = -1);
        virtual ~SnakeProjectDialog();
        void gamestart();

    private:

        //(*Handlers(SnakeProjectDialog)
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        void OnPanel1Paint(wxPaintEvent& event);
        void OnInit(wxInitDialogEvent& event);
        void OnButton1Click(wxCommandEvent& event);
        void OnPanel1KeyDown(wxKeyEvent& event);
        void OnPanel1LeftDown(wxMouseEvent& event);
        void OnPanel1Paint1(wxPaintEvent& event);
        //*)

        //(*Identifiers(SnakeProjectDialog)
        static const long ID_STATICBITMAP1;
        static const long ID_PANEL1;
        //*)

        //(*Declarations(SnakeProjectDialog)
        wxPanel* Panel1;
        wxStaticBitmap* StaticBitmap1;
        //*)
        DECLARE_EVENT_TABLE();
        std::vector <wxStaticBitmap*> Bmaps;
        wxStaticBitmap* owoc;
        game gra;
        snake waz;
        wxBitmap images[6];
};

#endif // SNAKEPROJECTMAIN_H
