// LibDevelop.cpp : メイン プロジェクト ファイルです。

#include "stdafx.h"

using namespace System;

#include "../src/RecordManager.h"

int main(array<System::String ^> ^args)
{
//    Console::WriteLine(L"Hello World");


	RecordManager ^rm = gcnew RecordManager;
#if 0

	rm->AddEvent("test desu");
	rm->AddEvent("SEHIKEN DESU");

	Console::WriteLine(rm->GetEvent(0)->date->ToString());
	Console::WriteLine(rm->GetEvent(0)->name);

	rm->SaveEventFile("test.txt");
#endif
	rm = gcnew RecordManager;
	rm->LoadEventFile("test.txt");
	//Console::WriteLine(rm->GetEvent(0)->begin_date.ToString());
	//Console::WriteLine(rm->GetEvent(0)->name);
	//Console::WriteLine(rm->GetSpan("test desu").ToString() + "\n");
//	Console::WriteLine(rm->GetSpan("test desu", DateTime(2016, 2, 3), DateTime(2016, 2, 4)).ToString());
	array<String^> ^names = rm->GetEventName(DateTime(2016, 2, 6) , DateTime(2016, 2, 7));

	for each (String ^name in names){
		Console::WriteLine(name);
	}

	return 0;


}
