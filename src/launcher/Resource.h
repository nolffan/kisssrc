// ----------------------------------------------------------------------- //
//
// MODULE  : RESOURCE.H
//
// PURPOSE : The resource ids of psycho.exe
//
// NOTES   : The ids are retail's (its resources and its code). The names are ours.
//
// ----------------------------------------------------------------------- //

#ifndef __RESOURCE_H__
#define __RESOURCE_H__

// The strings (StringMgr.h, GetResString)
#define IDS_ENUM_DISPLAYS		1
#define IDS_NO_RENDERERS		2
#define IDS_DISPLAYMGR_FAILED	3
#define IDS_APP_TITLE			4
#define IDS_INSERT_CD			5
#define IDS_NO_CURRENT_DIR		6
#define IDS_NO_CLIENT_EXE		7
#define IDS_NO_SETUP_EXE		8
#define IDS_CHOOSE_DISPLAY		9
#define IDS_CHOOSE_DISPLAY_TITLE 10
#define IDS_NO_BROWSER			11
#define IDS_NO_README			12
#define IDS_ADVANCED_HELP		13
#define IDS_HELP				14

// The dialogs and the icon
#define IDD_PSYCHO_DIALOG		102
#define IDR_MAINFRAME			128
#define IDD_ADVANCED			159
#define IDD_DISPLAY				160
#define IDD_TEXT				174

// The buttons of the main dialog: not in the template, CPsychoDlg::OnCreate
// makes them
#define IDC_PLAY				1000
#define IDC_DISPLAY				1001
#define IDC_ADVANCED			1002
#define IDC_UPDATES				1003
#define IDC_README				1004
#define IDC_QUIT				1005
#define IDC_GETLATEST			1006

// IDD_ADVANCED
#define IDC_OPTIONS_GROUP		1008
#define IDC_NO_SOUND			1009
#define IDC_NO_MUSIC			1010
#define IDC_NO_MOVIES			1011
#define IDC_NO_LIGHTMAP			1012
#define IDC_NO_FOG				1013
#define IDC_NO_LINES			1014
#define IDC_NO_MODELFB			1015
#define IDC_CMDLINE_GROUP		1016
#define IDC_NO_JOYSTICK			1017
#define IDC_NO_OPTSURF			1018
#define IDC_NO_TJUNCS			1019
#define IDC_NO_TRIPBUFF			1020
#define IDC_CMDLINE				1021
#define IDC_USE_CMDLINE			1022
#define IDC_WARNING				1023
#define IDC_NO_MULTITEX			1024
#define IDC_NO_ENVMAP			1025
#define IDC_NO_DX7CMDS			1026

// IDD_TEXT
#define IDC_TEXT				1025

// IDD_DISPLAY
#define IDC_DISPLAYS			1032
#define IDC_RESOLUTIONS			1033
#define IDC_RENDERERS			1034

#endif  // __RESOURCE_H__
