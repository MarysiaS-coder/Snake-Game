/***************************************************************
 * Name:      SnakeProjectApp.cpp
 * Purpose:   Code for Application Class
 * Author:     ()
 * Created:   2024-05-21
 * Copyright:  ()
 * License:
 **************************************************************/

#include "SnakeProjectApp.h"
//(*AppHeaders
#include "SnakeProjectMain.h"
#include <wx/image.h>
//*)

IMPLEMENT_APP(SnakeProjectApp);

bool SnakeProjectApp::OnInit()
{
    //(*AppInitialize
    bool wxsOK = true;
    wxInitAllImageHandlers();
    if ( wxsOK )
    {
    	SnakeProjectDialog Dlg(0);
    	SetTopWindow(&Dlg);
    	Dlg.ShowModal();
    	wxsOK = false;
    }
    //*)
    return wxsOK;

}
