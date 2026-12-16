#include "stdafx.h"
#include "RecordManager.h"

using System::Collections::ArrayList;

RecordManager::RecordManager()
{
	event_data = gcnew ArrayList;
}


System::Void RecordManager::AddEvent(Event^ new_event)
{
	event_data->Add(new_event);
}

RecordManager::Event^ RecordManager::GetEvent(int i)
{
	if (i >= event_data->Count){
		return nullptr;
	}

	return (Event^)(event_data[i]);
}


System::Void RecordManager::SaveEventFile(System::String^ filename)
{

}

System::Void RecordManager::LoadEventFile(System::String^ filename)
{

}
}