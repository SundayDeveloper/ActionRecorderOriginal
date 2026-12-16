// 勤怠ぽちっとくん.cpp : メイン プロジェクト ファイルです。

#include "stdafx.h"
#include "MainForm.h"

using namespace System;


[STAThreadAttribute]
int main(array<System::String ^> ^args)
{

	System::Windows::Forms::Application::EnableVisualStyles();
	System::Windows::Forms::Application::Run(gcnew 勤怠ぽちっとくん::MainForm);

    return 0;
}
