/***************************************************************
 * Name:      SnakeProjectMain.cpp
 * Purpose:   Code for Application Frame
 * Author:     ()
 * Created:   2024-05-21
 * Copyright:  ()
 * License:
 **************************************************************/
#include <cstring>
#include "SnakeProjectMain.h"
#include <wx/msgdlg.h>


//(*InternalHeaders(SnakeProjectDialog)
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/intl.h>
#include <wx/settings.h>
#include <wx/string.h>
//*)

//helper functions
enum wxbuildinfoformat {
    short_f, long_f };

wxString wxbuildinfo(wxbuildinfoformat format)
{
    wxString wxbuild(wxVERSION_STRING);

    if (format == long_f )
    {
#if defined(__WXMSW__)
        wxbuild << _T("-Windows");
#elif defined(__UNIX__)
        wxbuild << _T("-Linux");
#endif

#if wxUSE_UNICODE
        wxbuild << _T("-Unicode build");
#else
        wxbuild << _T("-ANSI build");
#endif // wxUSE_UNICODE
    }

    return wxbuild;
}

//(*IdInit(SnakeProjectDialog)
const long SnakeProjectDialog::ID_STATICBITMAP1 = wxNewId();
const long SnakeProjectDialog::ID_PANEL1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(SnakeProjectDialog,wxDialog)
    //(*EventTable(SnakeProjectDialog)
    //*)
END_EVENT_TABLE()

SnakeProjectDialog::SnakeProjectDialog(wxWindow* parent,wxWindowID id)
{
    //(*Initialize(SnakeProjectDialog)
    wxFlexGridSizer* FlexGridSizer1;

    Create(parent, wxID_ANY, _("wxWidgets app"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxCLOSE_BOX, _T("wxID_ANY"));
    FlexGridSizer1 = new wxFlexGridSizer(2, 2, 0, 0);
    FlexGridSizer1->AddGrowableCol(0);
    FlexGridSizer1->AddGrowableRow(0);
    FlexGridSizer1->AddGrowableRow(1);
    Panel1 = new wxPanel(this, ID_PANEL1, wxDefaultPosition, wxSize(500,500), wxTAB_TRAVERSAL|wxWANTS_CHARS, _T("ID_PANEL1"));
    Panel1->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_INFOBK));
    StaticBitmap1 = new wxStaticBitmap(Panel1, ID_STATICBITMAP1, wxBitmap(wxImage(_T("Bitmaps\\SnakeHeadD.png")).Rescale(wxSize(10,10).GetWidth(),wxSize(10,10).GetHeight())), wxPoint(152,104), wxSize(10,10), 0, _T("ID_STATICBITMAP1"));
    FlexGridSizer1->Add(Panel1, 1, wxALL|wxEXPAND, 0);
    SetSizer(FlexGridSizer1);
    FlexGridSizer1->Fit(this);
    FlexGridSizer1->SetSizeHints(this);
    Center();

    Panel1->Connect(wxEVT_PAINT,(wxObjectEventFunction)&SnakeProjectDialog::OnPanel1Paint1,0,this);
    Panel1->Connect(wxEVT_KEY_DOWN,(wxObjectEventFunction)&SnakeProjectDialog::OnPanel1KeyDown,0,this);
    Panel1->Connect(wxEVT_LEFT_DOWN,(wxObjectEventFunction)&SnakeProjectDialog::OnPanel1LeftDown,0,this);
    Connect(wxID_ANY,wxEVT_INIT_DIALOG,(wxObjectEventFunction)&SnakeProjectDialog::OnInit);
    //*)
    int score=0;
    gra.uptSnake(waz);
    gra.genFruit();
    gra.uptFruit();
    Bmaps.resize(6);
    Bmaps[0] = StaticBitmap1;
    for(int i=1;i<6;i++)
    {
        Bmaps[i] = new wxStaticBitmap(Panel1, wxNewId(), wxBitmap(wxImage(_T("Bitmaps\\SnakeBody.png")).Rescale(wxSize(10,10).GetWidth(),wxSize(10,10).GetHeight())), wxPoint(152,104), wxSize(10,10));
    }
    for(int i=0;i<6;i++)
    {
        Bmaps[i]->Move(((waz.getSnakeX(i)-1)*10),((waz.getSnakeY(i)-1)*10));
    }
    owoc = new wxStaticBitmap(Panel1, wxNewId(), wxBitmap(wxImage(_T("Bitmaps\\Fruit.png")).Rescale(wxSize(10,10).GetWidth(),wxSize(10,10).GetHeight())), wxPoint(152,104), wxSize(10,10));
    owoc->Move(((gra.getFruitX()-1)*10),((gra.getFruitY()-1)*10));
}


SnakeProjectDialog::~SnakeProjectDialog()
{
    //(*Destroy(SnakeProjectDialog)
    //*)
}

void SnakeProjectDialog::gamestart()
{
    char d='d';
    int score=0;
        while(true)
    {
        wxYield();
        Sleep(50);           // Waiting for 50ms
            char test=waz.getNewDirection();
            if(test=='w'||test=='s'||test=='a'||test=='d')
            {
                d=test;

            }
        int state=gra.checkState(d,waz.getSnakeX(0),waz.getSnakeY(0),waz.getSnakeX(1),waz.getSnakeY(1));  // Storing the current state in the state variable
        int extend=0;           // Setting integer variable extend as 0
        if(state==1)
            {
                waz.changeDirection(d); // If the state is equal to 1 change the direction to the one stored in d
            }
        if(gra.ateFruit(waz.getDirection(),waz.getSnakeX(0),waz.getSnakeY(0))) // Checking if the snake ate the fruit
           {
                gra.genFruit();     // If it has generating and updating new one, setting extend as 1, and incrementing score.
                gra.uptFruit();
                owoc->Move(((gra.getFruitX()-1)*10),((gra.getFruitY()-1)*10));
                extend=1;
                score++;
           }
        if(gra.isDead(waz.getDirection(),waz.getSnakeX(0),waz.getSnakeY(0)))
            {
                std::string tekst = "Przegrales! Twoj wynik to: " + std::to_string(score);
                wxMessageBox(tekst);
                break;
            }
        waz.mvSnake(extend);        // Moving the snake
        gra.uptSnake(waz);          // Updating the snake on the board
        switch(waz.getDirection())
        {
                case 'w':
                    Bmaps[0]->SetBitmap(wxBitmap(wxImage(_T("Bitmaps\\SnakeHeadW.png"))));
                    break;
                case 's':
                    Bmaps[0]->SetBitmap(wxBitmap(wxImage(_T("Bitmaps\\SnakeHeadS.png"))));
                    break;
                case 'a':
                    Bmaps[0]->SetBitmap(wxBitmap(wxImage(_T("Bitmaps\\SnakeHeadA.png"))));
                    break;
                case 'd':
                    Bmaps[0]->SetBitmap(wxBitmap(wxImage(_T("Bitmaps\\SnakeHeadD.png"))));
                    break;
        }
        if(waz.getLength()!=Bmaps.size())
        {
            Bmaps.push_back(new wxStaticBitmap(Panel1, wxNewId(), wxBitmap(wxImage(_T("Bitmaps\\SnakeBody.png")).Rescale(wxSize(10,10).GetWidth(),wxSize(10,10).GetHeight())), wxPoint(waz.getSnakeX(waz.getLength()-1)*10,waz.getSnakeY(waz.getLength()-1)*10), wxSize(10,10)));
        }
        Bmaps[0]->Move((waz.getSnakeX(0)-1)*10,(waz.getSnakeY(0)-1)*10);
        for(int i=1;i<waz.getLength();i++)
        {
            Bmaps[i]->Move((waz.getSnakeX(i)-1)*10,(waz.getSnakeY(i)-1)*10);
        }
    }
}

void SnakeProjectDialog::OnQuit(wxCommandEvent& event)
{
    Close();
}

void SnakeProjectDialog::OnAbout(wxCommandEvent& event)
{
    wxString msg = wxbuildinfo(long_f);
    wxMessageBox(msg, _("Welcome to..."));
}

void SnakeProjectDialog::OnPanel1Paint(wxPaintEvent& event)
{

}

void SnakeProjectDialog::OnInit(wxInitDialogEvent& event)
{

}

void SnakeProjectDialog::OnPanel1KeyDown(wxKeyEvent& event)
{
    waz.changeNewDirection(event.GetUnicodeKey());
    switch(waz.getNewDirection())
    {
        case 'W':
            waz.changeNewDirection('w');
            break;
        case 'S':
            waz.changeNewDirection('s');
            break;
        case 'A':
            waz.changeNewDirection('a');
            break;
        case 'D':
            waz.changeNewDirection('d');
            break;
        default:
            waz.changeNewDirection(' ');
            break;
    }
}

void SnakeProjectDialog::OnPanel1LeftDown(wxMouseEvent& event)
{
    gamestart();
}

void SnakeProjectDialog::OnPanel1Paint1(wxPaintEvent& event)
{
}
