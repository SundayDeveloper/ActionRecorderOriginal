#pragma once



ref class RecordManager
{
public:
	typedef ref struct _Event{
		System::String ^event_ame;
		System::DateTime ^date;
	} Event;

private:
	System::Collections::ArrayList ^event_data;
	
public:
	RecordManager();

	System::Void AddEvent(Event^ new_event);
	Event^ GetEvent(int i);


	System::Void SaveEventFile(System::String^ filename);
	System::Void LoadEventFile(System::String^ filename);


};

