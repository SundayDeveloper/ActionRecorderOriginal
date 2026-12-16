#include "stdafx.h"
#include "ViewerComponent.h"

namespace GUIDevelop {
	System::Void ViewerComponent::PrintSummary(::RecordManager ^Record, DateTime begin_date, DateTime end_date)
	{
		if (::RecordManager::IsNull(Record)){
			return;
		}
		result_textBox->Clear();
		array<String^> ^names = Record->GetEventName(begin_date, end_date);
#if 0
		if(names->Length <= 1){
			return;
		}
#endif
		for each (String^ name in names){
			TimeSpan span = Record->GetSpan(name, begin_date, end_date);
			String ^sspan = span.ToString();
			if (sspan->Contains(".")){
				sspan = sspan->Substring(0, sspan->IndexOf("."));
			}
			result_textBox->AppendText(name + ": " + sspan + "\r\n");
		}
	}
}