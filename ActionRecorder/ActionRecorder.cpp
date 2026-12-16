// ActionRecorder.cpp : メイン プロジェクト ファイルです。

#include "stdafx.h"
#include "MainForm.h"
using namespace System;

using ActionRecorder::MainForm;

[STAThreadAttribute]
int main(array<System::String ^> ^args)
{
	System::Windows::Forms::Application::EnableVisualStyles();
	System::Windows::Forms::Application::Run(gcnew MainForm);

    return 0;
}
