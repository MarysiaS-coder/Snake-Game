/***************************************************************
 * Name:      SnakeProjectApp.h
 * Purpose:   Defines Application Class
 * Author:     ()
 * Created:   2024-05-21
 * Copyright:  ()
 * License:
 **************************************************************/

#ifndef SNAKEPROJECTAPP_H
#define SNAKEPROJECTAPP_H

#include <wx/app.h>
#include <wx/thread.h>

class SnakeProjectApp : public wxApp
{
    public:
        virtual bool OnInit();
};

#endif // SNAKEPROJECTAPP_H
