#include "RecordManager.h"

using System::Void;
using System::Int32;
using System::Boolean;
using System::String;
using System::Collections::ArrayList;
using System::DateTime;
using System::TimeSpan;
using System::IO::StreamWriter;
using System::IO::StreamReader;
using System::IO::File;
RecordManager::RecordManager()
{
	event_data = gcnew ArrayList;
}


System::Void RecordManager::ClearEvents()
{
	event_data->Clear();
	event_data = gcnew ArrayList;
}
Void RecordManager::AddEvent(Event^ new_event)
{
#if 0
	if (event_data->Count >= 1){
		Event^ previous_event = (Event^)event_data[event_data->Count - 1];
		if (!previous_event->name->CompareTo(new_event->name)){
			return;
		}

		previous_event->end_date = new_event->begin_date;
		previous_event->span = previous_event->end_date.Subtract(previous_event->begin_date);
	}

	new_event->span = TimeSpan(0);
	event_data->Add(new_event);
#else
	int index = GetInsertIndex(new_event->begin_date);

	new_event->span = TimeSpan(0);
	event_data->Insert(index, new_event);

	if (GetNumberOfEvents() == 1){
		return;
	}

	if (index > 0 ){
		Event^ previous_event = (Event^)event_data[index - 1];
		if (!previous_event->name->CompareTo(new_event->name)){
			event_data->RemoveAt(index );
			return;
		}

		previous_event->end_date = new_event->begin_date;
		previous_event->span = previous_event->end_date.Subtract(previous_event->begin_date);
	} 

	if (index < GetNumberOfEvents() - 1){
		Event^ next_event = (Event^)event_data[index + 1];
		if (!next_event->name->CompareTo(new_event->name)){
			event_data->RemoveAt(index + 1);
		}

		if (index + 1 >= GetNumberOfEvents()){
			return;
		}

		new_event->end_date = next_event->begin_date;
		new_event->span = new_event->end_date.Subtract(new_event->begin_date);
	}
#endif

}

System::Void RecordManager::AddEvent(System::String^ new_event_name,
									 System::DateTime begin_date)
{
	Event^ new_event = gcnew Event;
	new_event->name = new_event_name;
	new_event->begin_date = begin_date;
#if 1
	new_event->begin_date = DateTime(new_event->begin_date.Year,
		new_event->begin_date.Month,
		new_event->begin_date.Day,
		new_event->begin_date.Hour,
		new_event->begin_date.Minute,
		0);
#endif
	this->AddEvent(new_event);
}

Void RecordManager::AddEvent(String^ new_event_name)
{
	this->AddEvent(new_event_name, DateTime::Now);
}

System::Int32 RecordManager::GetInsertIndex(System::DateTime begin_date)
{
	int num_data = this->GetNumberOfEvents();
	Event ^exevent;
	if (num_data == 0){
		return 0;
	}

	exevent = (Event^)(event_data[0]);
	if (exevent->begin_date.CompareTo(begin_date) > 0)
	{
		return 0;
	}

	exevent = (Event^)(event_data[num_data -1]);
	if (exevent->begin_date.CompareTo(begin_date) < 0)
	{
		return num_data;
	}

	int index;
	for (index = event_data->Count - 1; index >= 0; index--){
		exevent = (Event^)(event_data[index]);
		if (exevent->begin_date.CompareTo(begin_date) <= 0){
			return index + 1;
		}
	}
}

Int32 RecordManager::GetNumberOfEvents()
{
	return event_data->Count;
}

RecordManager::Event^ RecordManager::GetEvent(int i)
{
	if (i >= event_data->Count){
		return nullptr;
	}

	return (Event^)(event_data[i]);
}

Boolean RecordManager::NameMatch(Event^ examined_event, String^ name)
{
	return !name->CompareTo(examined_event->name);
}

Boolean RecordManager::DateMatch(Event^ examined_event, DateTime date)
{
	String^ key_string		= date.ToString("yyyy/MM/dd");
	String ^examined_string = examined_event->begin_date.ToString("yyyy/MM/dd");

	return !key_string->CompareTo(examined_string);
}

Boolean RecordManager::TermMatch(Event^ examined_event, DateTime begin_date, DateTime end_date)
{
	return examined_event->begin_date >= begin_date && examined_event->begin_date <= end_date;
}

TimeSpan RecordManager::GetSpan(String^ event_name, DateTime begin_date, DateTime end_date, Int32 search_type)
{
	TimeSpan span(0);
	int i;
	for (i = 0; i < event_data->Count; i++){
		Event^ examined_event = (Event^)event_data[i];

		if ((search_type & (Int32)SearchType::ByName) && !NameMatch(examined_event, event_name)){
			continue;
		}

		if ((search_type & (Int32)SearchType::ByBeginDate) && !DateMatch(examined_event, begin_date)){
			continue;
		}

		if ((search_type & (Int32)SearchType::ByTerm) && !TermMatch(examined_event, begin_date, end_date)){
			continue;
		}
		
		span = span.Add(examined_event->span);
	}

	return span;
}

array<String^>^ RecordManager::GetEventName(System::DateTime begin_date, System::DateTime end_date, Int32 search_type)
{
	if (event_data->Count == 0){
		return gcnew array<String^>(0);
	}

	ArrayList ^name_list = gcnew ArrayList;
	int i, j;
	Event^ examined_event;
	System::String^ recorded_name = "default";
	for (i = 0; i < event_data->Count; i++){
		 examined_event = (Event^)event_data[i];

		if ((search_type & (Int32)SearchType::ByTerm) && !TermMatch(examined_event, begin_date, end_date)){
			continue;
		}

		if ((search_type & (Int32)SearchType::ByBeginDate) && !DateMatch(examined_event, begin_date)){
			continue;
		}

		Boolean already_recorded = false;
		for (j = 0; j < name_list->Count; j++){
			recorded_name = (String^) name_list[j];
			if (NameMatch(examined_event, recorded_name)){
				already_recorded = true;
				break;
			}
		}

		if (already_recorded){
			continue;
		}

		name_list->Add(examined_event->name);
	}

	return ((array < String^>^)(name_list->ToArray(examined_event->name->GetType())));
}
array<System::String^>^ RecordManager::GetEventName()
{
	return this->GetEventName(DateTime(0), DateTime(0), 0);
}
array<System::String^>^ RecordManager::GetEventName(System::DateTime begin_date)
{
	return this->GetEventName(begin_date, DateTime(0), (Int32)SearchType::ByBeginDate);
}

array<System::String^>^ RecordManager::GetEventName(System::DateTime begin_date, System::DateTime end_date)
{
	return this->GetEventName(begin_date, end_date.AddDays(1), (Int32)SearchType::ByTerm);
}


TimeSpan RecordManager::GetSpan(String^ event_name)
{
	return GetSpan(event_name, DateTime(0), DateTime(0), (Int32)SearchType::ByName);
}

TimeSpan RecordManager::GetSpan(System::String^ event_name, System::DateTime begin_date)
{
	return GetSpan(event_name, begin_date, DateTime(0), (Int32)(SearchType::ByName | SearchType::ByBeginDate));
}

TimeSpan RecordManager::GetSpan(String^ event_name, DateTime begin_date, DateTime end_date)
{
		return GetSpan(event_name, begin_date, end_date.AddDays(1), (Int32)(SearchType::ByName | SearchType::ByTerm));
}

Void RecordManager::SaveEventFile(String^ filename)
{
	StreamWriter ^sw = gcnew StreamWriter(filename);

	for each (Event^ event_datum in event_data){
//		sw->WriteLine(event_datum->begin_date + " " + event_datum->name);
		sw->WriteLine(event_datum->begin_date);
		sw->WriteLine(event_datum->name);
		sw->WriteLine(event_datum->description);
	}

	sw->Close();
}

Void RecordManager::LoadEventFile(String^ filename)
{
	event_data->Clear();
	event_data = gcnew ArrayList;

	if (!File::Exists(filename)){
		return;
	}

	StreamReader ^sr = gcnew StreamReader(filename);
	
	while (!sr->EndOfStream){
		Event ^new_event = gcnew Event;
		new_event->begin_date = DateTime::Parse(sr->ReadLine());
		new_event->name = sr->ReadLine();
		new_event->description = sr->ReadLine();
		this->AddEvent(new_event);

//		this->AddEvent(ParseLine(sr->ReadLine()));
	}

	sr->Close();
}

RecordManager::Event^ RecordManager::ParseLine(String ^line)
{
	Event ^new_event = gcnew Event;
	
	int date_length = line->IndexOf(" ", line->IndexOf(" ", 0) + 1) + 1;

	new_event->begin_date = DateTime::Parse(line->Substring(0, date_length));
	new_event->name = line->Substring(date_length);

	return new_event;
}

Boolean RecordManager::IsNull(RecordManager ^rm)
{
	return rm == nullptr;
}