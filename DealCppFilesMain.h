/***************************************************************
 * Name:      DealCppFilesMain.h
 * Purpose:   Defines Application Frame
 * Author:    thb (qq1552989@126.com)
 * Created:   2025-10-01
 * Copyright: thb (kerysoft.com)
 * License:
 **************************************************************/

#ifndef DEALCPPFILESMAIN_H
#define DEALCPPFILESMAIN_H

//(*Headers(DealCppFilesDialog)
#include <wx/button.h>
#include <wx/dialog.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
//*)

class DealCppFilesDialog: public wxDialog
{
    public:

        DealCppFilesDialog(wxWindow* parent,wxWindowID id = -1);
        virtual ~DealCppFilesDialog();

    private:

        //(*Handlers(DealCppFilesDialog)
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        void OnStartClick(wxCommandEvent& event);
        void OnToUTF8Click(wxCommandEvent& event);
        void OnToGBKClick(wxCommandEvent& event);
        void OnSearchMakefileClick(wxCommandEvent& event);
        void OnFormatClick(wxCommandEvent& event);
        void OnExploreClick(wxCommandEvent& event);
        void OnDealRcFile(wxCommandEvent& event);
        //*)

        //(*Identifiers(DealCppFilesDialog)
        static const wxWindowID ID_STATICTEXT1;
        static const wxWindowID ID_TEXTCTRL1;
        static const wxWindowID ID_STATICTEXT2;
        static const wxWindowID ID_TEXTCTRL2;
        static const wxWindowID ID_STATICTEXT3;
        static const wxWindowID ID_TEXTCTRL3;
        static const wxWindowID ID_STATICTEXT4;
        static const wxWindowID ID_STATICTEXT5;
        static const wxWindowID ID_BUTTON1;
        static const wxWindowID ID_BUTTON2;
        static const wxWindowID ID_BUTTON3;
        static const wxWindowID ID_STATICTEXT6;
        static const wxWindowID ID_BUTTON4;
        static const wxWindowID ID_BUTTON5;
        static const wxWindowID ID_BUTTON6;
        static const wxWindowID ID_BUTTON7;
        static const wxWindowID ID_BUTTON8;
        static const wxWindowID ID_BUTTON9;
        //*)

        //(*Declarations(DealCppFilesDialog)
        wxButton* Button1;
        wxButton* Button2;
        wxButton* Button3;
        wxButton* Button4;
        wxButton* Button5;
        wxButton* Button6;
        wxButton* Button7;
        wxButton* Button8;
        wxButton* Button9;
        wxStaticText* StaticResult;
        wxStaticText* StaticText1;
        wxStaticText* StaticText2;
        wxStaticText* StaticText3;
        wxStaticText* StaticText4;
        wxStaticText* StaticText5;
        wxTextCtrl* TextNewFunc;
        wxTextCtrl* TextOldFunc;
        wxTextCtrl* TextPath;
        //*)

        DECLARE_EVENT_TABLE()
};

#endif // DEALCPPFILESMAIN_H
