#include "stdafx.h"
#include "SumUpControl.h"

namespace GUIDevelop {

	System::Void SumUpControl::SumUp_button1_Click(System::Object^  sender, System::EventArgs^  e){
		if (::RecordManager::IsNull(Record)){
			return;
		}

		ViewerForm ^form = gcnew ViewerForm;
		DateTime begin_time = DateTime::Parse(dateTimePicker1->Text);
		DateTime end_time    = DateTime::Parse(dateTimePicker2->Text);
		form->PrintSummary(Record, begin_time, end_time);
		form->ShowDialog();
	}

}