#pragma once

public ref class RecordManager
{
public:
	ref struct Event{
		System::String ^name;
		System::String ^description;
		System::DateTime begin_date;
		System::DateTime end_date;
		System::TimeSpan span;
	} ;

	enum class SearchType : System::Int32{ ByName = 0x01, ByBeginDate = 0x02, ByTerm = 0x04 };

protected:
	System::Collections::ArrayList ^event_data;
	
public:
	RecordManager();

	System::Void ClearEvents();
	System::Void AddEvent(Event^ new_event);
	System::Void AddEvent(System::String^ new_event_name, System::DateTime begin_date);
	System::Void AddEvent(System::String^ new_event_name);
	System::Int32 GetInsertIndex(System::DateTime begin_date);
	System::Int32 GetNumberOfEvents();
	Event^ GetEvent(int i);

protected:
	System::Boolean NameMatch(Event^ examined_event, System::String^ name);
	System::Boolean DateMatch(Event^ examined_event , System::DateTime date);
	System::Boolean TermMatch(Event^ examined_event, System::DateTime begin_date, System::DateTime end_date);

protected:
	array<System::String^>^ GetEventName(System::DateTime begin_date, System::DateTime end_date, System::Int32 search_type);
public:
	array<System::String^>^ GetEventName();
	array<System::String^>^ GetEventName(System::DateTime begin_date);
	array<System::String^>^ GetEventName(System::DateTime begin_date, System::DateTime end_date);

protected:
	System::TimeSpan GetSpan(System::String^ event_name, System::DateTime begin_date, System::DateTime end_date, System::Int32 search_type);
public:
	System::TimeSpan GetSpan(System::String^ event_name);
	System::TimeSpan GetSpan(System::String^ event_name, System::DateTime begin_date);
	System::TimeSpan GetSpan( System::String^ event_name, System::DateTime begin_date, System::DateTime end_date);

	System::Void SaveEventFile(System::String^ filename);
	System::Void LoadEventFile(System::String^ filename);
protected:
	Event^ ParseLine(System::String ^line);

public:
	static System::Boolean IsNull(RecordManager ^rm);
};

