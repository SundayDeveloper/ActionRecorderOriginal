#include "stdafx.h"
#include "ViewerForm.h"

namespace GUIDevelop {
	System::Void ViewerForm::PrintSummary(::RecordManager ^Record, DateTime begin_date, DateTime end_date)
	{
		this->viewerComponent1->PrintSummary(Record, begin_date, end_date);
	}
}
