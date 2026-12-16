#include "stdafx.h"
#include "InputControl.h"


namespace GUIDevelop {
	using System::String;
	using System::Windows::Forms::DialogResult;

	System::Void InputControl::UpdateEventNameComboBox()
	{
		if (RecordManager::IsNull(Record)){
			return;
		}

		EventName_comboBox->Items->Clear();
		EventName_comboBox->Items->AddRange(Record->GetEventName());
	}

	System::Void InputControl::Apply_button_Click(System::Object^  sender, System::EventArgs^  e)
	{
		if (RecordManager::IsNull(Record)){
			return;
		}

		String^ new_event_name = EventName_comboBox->Text->Trim();
		
		if (new_event_name->Length == 0){
			return;
		}

		if (MessageBox::Show("Really Apply?", "Notice", MessageBoxButtons::YesNo) == DialogResult::No){
			return;
		}

		Record->AddEvent(new_event_name);

		UpdateEventNameComboBox();

		EventName_comboBox->Text = new_event_name;
		
		if (Record->GetNumberOfEvents() == 1){
			return;
		}

		RecordManager::Event ^last_event = Record->GetEvent(Record->GetNumberOfEvents() - 2);

		MessageBox::Show(last_event->name + " : " + last_event->span, "Last Event");
	}
		
	System::Void InputControl::EventName_comboBox_KeyDown(System::Object^  sender, System::Windows::Forms::KeyEventArgs^  e)
	{
		if (e->KeyCode != System::Windows::Forms::Keys::Enter){
			return;
		}

		this->Apply_button_Click(nullptr, nullptr);

	}
}