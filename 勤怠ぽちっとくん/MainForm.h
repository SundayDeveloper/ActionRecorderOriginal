#pragma once

#include "RecordManager.h"
#include "InputDateTimeForm.h"

namespace 勤怠ぽちっとくん {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using System::Collections::ArrayList;
	/// <summary>
	/// MainForm の概要
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
		{
			InitializeComponent();
			//
			//TODO: ここにコンストラクター コードを追加します
			//
			user_button_list = gcnew ArrayList;
			user_button_list->Add(this->LeaveButton);
			user_button_list->Add(this->RestButton);

			this->RestButton->Click  += gcnew EventHandler(this, &MainForm::RegistEvent);
			this->LeaveButton->Click += gcnew EventHandler(this, &MainForm::LeaveOffice);


			System::Windows::Forms::MenuItem ^menuitem;
			this->RestButton->ContextMenu = gcnew System::Windows::Forms::ContextMenu();
			menuitem = gcnew System::Windows::Forms::MenuItem();
			menuitem = gcnew System::Windows::Forms::MenuItem();
			menuitem->Name = this->RestButton->Text;
			menuitem->Text = "時間を指定して登録";
			this->RestButton->ContextMenu->MenuItems->Add(menuitem);
			menuitem->Click += gcnew EventHandler(this, &MainForm::AddMenuClick);
			
			job = gcnew RecordManager;
			this->LoadJobNames();
			
			rm = gcnew RecordManager;
			rm->LoadEventFile("eventdata.txt");

			InputDateTimeForm ^form = gcnew InputDateTimeForm();


		}

	protected:
		/// <summary>
		/// 使用中のリソースをすべてクリーンアップします。
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}

			this->SaveJobNames();
			rm->SaveEventFile("eventdata.txt");
		}

	protected:
	private: System::Windows::Forms::Button^  register_button;
	private: System::Windows::Forms::GroupBox^  JobButtonGroupBox;
	private: System::Windows::Forms::TextBox^  JobNameTextBox;

	private: System::Windows::Forms::GroupBox^  JobRegisterGroupBox;
	private: System::Windows::Forms::Button^  LeaveButton;
	private: System::Windows::Forms::Button^  RestButton;

	private: ArrayList ^user_button_list;
	private:
		/// <summary>
		/// 必要なデザイナー変数です。
		/// </summary>
		System::ComponentModel::Container ^components;
		RecordManager ^rm, ^job;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// デザイナー サポートに必要なメソッドです。このメソッドの内容を
		/// コード エディターで変更しないでください。
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^  resources = (gcnew System::ComponentModel::ComponentResourceManager(MainForm::typeid));
			this->register_button = (gcnew System::Windows::Forms::Button());
			this->JobButtonGroupBox = (gcnew System::Windows::Forms::GroupBox());
			this->LeaveButton = (gcnew System::Windows::Forms::Button());
			this->RestButton = (gcnew System::Windows::Forms::Button());
			this->JobNameTextBox = (gcnew System::Windows::Forms::TextBox());
			this->JobRegisterGroupBox = (gcnew System::Windows::Forms::GroupBox());
			this->JobButtonGroupBox->SuspendLayout();
			this->JobRegisterGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// register_button
			// 
			this->register_button->Location = System::Drawing::Point(335, 60);
			this->register_button->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->register_button->Name = L"register_button";
			this->register_button->Size = System::Drawing::Size(61, 25);
			this->register_button->TabIndex = 1;
			this->register_button->Text = L"登録";
			this->register_button->UseVisualStyleBackColor = true;
			this->register_button->Click += gcnew System::EventHandler(this, &MainForm::register_button_Click);
			// 
			// JobButtonGroupBox
			// 
			this->JobButtonGroupBox->Controls->Add(this->LeaveButton);
			this->JobButtonGroupBox->Controls->Add(this->RestButton);
			this->JobButtonGroupBox->Location = System::Drawing::Point(15, 23);
			this->JobButtonGroupBox->Name = L"JobButtonGroupBox";
			this->JobButtonGroupBox->Size = System::Drawing::Size(417, 90);
			this->JobButtonGroupBox->TabIndex = 2;
			this->JobButtonGroupBox->TabStop = false;
			this->JobButtonGroupBox->Text = L"記録ボタン";
			// 
			// LeaveButton
			// 
			this->LeaveButton->Location = System::Drawing::Point(16, 48);
			this->LeaveButton->Name = L"LeaveButton";
			this->LeaveButton->Size = System::Drawing::Size(382, 23);
			this->LeaveButton->TabIndex = 1;
			this->LeaveButton->Text = L"退勤";
			this->LeaveButton->UseVisualStyleBackColor = true;
			// 
			// RestButton
			// 
			this->RestButton->Location = System::Drawing::Point(16, 22);
			this->RestButton->Name = L"RestButton";
			this->RestButton->Size = System::Drawing::Size(382, 23);
			this->RestButton->TabIndex = 0;
			this->RestButton->Text = L"休憩";
			this->RestButton->UseVisualStyleBackColor = true;
			// 
			// JobNameTextBox
			// 
			this->JobNameTextBox->Location = System::Drawing::Point(14, 24);
			this->JobNameTextBox->Name = L"JobNameTextBox";
			this->JobNameTextBox->Size = System::Drawing::Size(382, 25);
			this->JobNameTextBox->TabIndex = 0;
			this->JobNameTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MainForm::JobNameTextBox_KeyPress);
			// 
			// JobRegisterGroupBox
			// 
			this->JobRegisterGroupBox->Controls->Add(this->JobNameTextBox);
			this->JobRegisterGroupBox->Controls->Add(this->register_button);
			this->JobRegisterGroupBox->Location = System::Drawing::Point(17, 120);
			this->JobRegisterGroupBox->Name = L"JobRegisterGroupBox";
			this->JobRegisterGroupBox->Size = System::Drawing::Size(415, 92);
			this->JobRegisterGroupBox->TabIndex = 4;
			this->JobRegisterGroupBox->TabStop = false;
			this->JobRegisterGroupBox->Text = L"ジョブ登録";
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 18);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(468, 225);
			this->Controls->Add(this->JobRegisterGroupBox);
			this->Controls->Add(this->JobButtonGroupBox);
			this->Font = (gcnew System::Drawing::Font(L"メイリオ", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Margin = System::Windows::Forms::Padding(2, 5, 2, 5);
			this->Name = L"MainForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"勤怠ぽちっと記録くん";
			this->JobButtonGroupBox->ResumeLayout(false);
			this->JobRegisterGroupBox->ResumeLayout(false);
			this->JobRegisterGroupBox->PerformLayout();
			this->ResumeLayout(false);

		}
#pragma endregion

private: System::Void AddButton(String ^job_name)
{
	System::Windows::Forms::Button ^new_button;

	int y_incrment = 26;

	this->JobButtonGroupBox->SuspendLayout();
	this->JobRegisterGroupBox->SuspendLayout();
	this->SuspendLayout();

	this->Height += y_incrment;
	this->JobButtonGroupBox->Height += y_incrment;
	this->JobRegisterGroupBox->Top += y_incrment;

	for each (Button ^ub in user_button_list){
		ub->Top += y_incrment;
	}

	//新しいボタンのインスタンス作成
	new_button = (gcnew System::Windows::Forms::Button());
	new_button->Location = System::Drawing::Point(16, 22);
	new_button->Name = job_name;
	new_button->Size = this->LeaveButton->Size;
	new_button->TabIndex = 1;
	new_button->Text = job_name;
	new_button->UseVisualStyleBackColor = true;
	new_button->Click += gcnew EventHandler(this, &MainForm::RegistEvent);


	//新しいボタンにコンテキストメニューを追加
	System::Windows::Forms::MenuItem ^menuitem;
	new_button->ContextMenu = gcnew System::Windows::Forms::ContextMenu();

	menuitem = gcnew System::Windows::Forms::MenuItem();
	menuitem->Name = job_name;
	menuitem->Text = "削除";
	new_button->ContextMenu->MenuItems->Add(menuitem);
	menuitem->Click += gcnew EventHandler(this, &MainForm::DeleteMenuClick);

	menuitem = gcnew System::Windows::Forms::MenuItem();
	menuitem->Name = job_name;
	menuitem->Text = "時間を指定して登録";
	new_button->ContextMenu->MenuItems->Add(menuitem);
	menuitem->Click += gcnew EventHandler(this, &MainForm::AddMenuClick);


	//ボタンをグループボックスに追加
	this->JobButtonGroupBox->Controls->Add(new_button);

	this->JobButtonGroupBox->ResumeLayout(false);
	this->JobRegisterGroupBox->ResumeLayout(false);
	this->JobRegisterGroupBox->PerformLayout();
	this->ResumeLayout(false);

	//ボタンリストに当たらしいボタンを登録
	user_button_list->Add(new_button);

	int i, n;
	n = user_button_list->Count;
	((System::Windows::Forms::Button^)(user_button_list[0]))->TabIndex = n - 1;
	((System::Windows::Forms::Button^)(user_button_list[1]))->TabIndex = n - 2;

	for (i = 2; i < n; i++){
		((System::Windows::Forms::Button^)(user_button_list[i]))->TabIndex =n -  i  -  1;
	}


}
private: System::Void register_button_Click(System::Object^  sender, System::EventArgs^  e) {
	String ^job_name = JobNameTextBox->Text->Trim();

	if (job_name->Length == 0){
		MessageBox::Show("ジョブ名欄が未記入です。");
		return;
	}

	for each (Button ^ub in user_button_list){
		if (!ub->Text->CompareTo(job_name)){
			MessageBox::Show("ジョブ名" + job_name + "は登録済みです。");
			return;
		}
	}

	job->AddEvent(job_name);
	this->AddButton(job_name);

}

private: System::Void DeleteMenuClick(Object ^sender, EventArgs  ^e){
	System::Windows::Forms::MenuItem ^menuitem = (System::Windows::Forms::MenuItem^)sender;

	if (MessageBox::Show("本当に" + menuitem->Name + "ボタンを削除しますか?",
						 "確認", System::Windows::Forms::MessageBoxButtons::YesNoCancel)
		!= System::Windows::Forms::DialogResult::Yes){
		return;
	}

	this->JobButtonGroupBox->SuspendLayout();
	this->JobRegisterGroupBox->SuspendLayout();
	this->SuspendLayout();

	int y_increment = -26;

	this->Height += y_increment;
	this->JobButtonGroupBox->Height += y_increment;
	this->JobRegisterGroupBox->Top += y_increment;


	int remove_index;
	for (int i = 0; i < user_button_list->Count; i++){
		Button ^button = (Button^)user_button_list[i];

		if (!button->Name->CompareTo(menuitem->Name)){
			y_increment = 0;
			remove_index = i;
			button->Visible = false;
			continue;
		}

		button->Top += y_increment;
	
	}


	this->JobButtonGroupBox->ResumeLayout(false);
	this->JobRegisterGroupBox->ResumeLayout(false);
	this->JobRegisterGroupBox->PerformLayout();
	this->ResumeLayout(false);

	user_button_list->RemoveAt(remove_index);

}

private: System::Void AddMenuClick(Object ^sender, EventArgs  ^e){

	System::Windows::Forms::MenuItem ^menuitem = (System::Windows::Forms::MenuItem^)sender;

	InputDateTimeForm ^form = gcnew InputDateTimeForm();
	if (form->ShowDialog() != System::Windows::Forms::DialogResult::OK){
		return;
	}

	if (MessageBox::Show("本当に" + menuitem->Name + "を" + form->dateTimePicker1->Value.ToString() + "に追加しますか?", "確認",
		System::Windows::Forms::MessageBoxButtons::YesNo)
		!= System::Windows::Forms::DialogResult::Yes){

		return;

	}

	rm->AddEvent(menuitem->Name, form->dateTimePicker1->Value);
	rm->SaveEventFile("eventdata.txt");
}


private: System::Void LoadJobNames(){

	String^ filename = "jobnames.txt";

	if (!System::IO::File::Exists(filename)){
		return;
	}

	job->LoadEventFile(filename);
	array<String^> ^event_names = job->GetEventName();
#if 1
	for each (String^ event_name in job->GetEventName()){
#else
	for (int i = event_names->Length - 1; i >= 0; i--){
#endif
		this->AddButton(event_name);
	}
}

private: System::Void SaveJobNames(){
	String^ filename = "jobnames.txt";

	job->ClearEvents();

	Button ^button;
	System::DateTime mynow = System::DateTime::Now;
	for (int i = 2; i < user_button_list->Count; i++){
		button = (Button^)user_button_list[i];
		job->AddEvent(button->Text, mynow.AddMinutes(i));
	}
	job->SaveEventFile(filename);
}

private: System::Void RegistEvent(Object ^sender, EventArgs ^e)
{

	Button ^button = (Button^)sender;
	int last_event_index = rm->GetNumberOfEvents() - 1;
	RecordManager::Event ^last_event;
	TimeSpan accumulated_span, temporary_span;
	System::String ^confirmation_message = gcnew System::String("本当に" + button->Text + "を開始しますか?");


	if (last_event_index >= 0){
		last_event = rm->GetEvent(last_event_index);
		temporary_span = DateTime::Now.Subtract(last_event->begin_date);
		temporary_span = TimeSpan(temporary_span.Days, temporary_span.Hours, temporary_span.Minutes, 0);
		accumulated_span = rm->GetSpan(last_event->name);
		accumulated_span = accumulated_span.Add(temporary_span);
		Console::WriteLine(accumulated_span.ToString());
		accumulated_span = TimeSpan(accumulated_span.Days, accumulated_span.Hours, accumulated_span.Minutes, 0);
		Console::WriteLine(accumulated_span.ToString());
		Console::WriteLine();
		confirmation_message += "\n\n現在のジョブ: " + last_event->name + "\n"
 							 +  "経過時間: " + temporary_span.ToString() + "\n"
							 + "累計時間: " + accumulated_span.ToString();
	}




	if (MessageBox::Show(confirmation_message, "確認",
		System::Windows::Forms::MessageBoxButtons::YesNo)
		!= System::Windows::Forms::DialogResult::Yes){

		return;

	}

	rm->AddEvent(button->Text);
	rm->SaveEventFile("eventdata.txt");
}

private: System::Void LeaveOffice(Object ^sender, EventArgs ^e)
{
	Button ^button = (Button^)sender;
	if (MessageBox::Show("本当に退勤しますか?",
						 "確認",
		System::Windows::Forms::MessageBoxButtons::YesNo)
		!= System::Windows::Forms::DialogResult::Yes){
		return;

	}

	if (MessageBox::Show("本当ですね?",
		"退勤確認",
		System::Windows::Forms::MessageBoxButtons::YesNo)
		!= System::Windows::Forms::DialogResult::Yes){

		return;
	}

	rm->AddEvent(button->Text);

	array<System::String^>^ event_names;
	event_names = rm->GetEventName();

	array<TimeSpan> ^spans = gcnew array<TimeSpan>(event_names->Length);

	for (int i = 0; i < event_names->Length; i++){
		spans[i] = rm->GetSpan(event_names[i]);
	}


	DateTime now = rm->GetEvent(0)->begin_date;
	String ^export_filename = "record" + now.Year.ToString("0000")
									   + now.Month.ToString("00")
									   + now.Day.ToString("00")+ ".txt";

	IO::StreamWriter ^sw = gcnew IO::StreamWriter(export_filename, false, System::Text::Encoding::Unicode);

	RecordManager::Event ^begin = rm->GetEvent(0);
	RecordManager::Event ^finish = rm->GetEvent(rm->GetNumberOfEvents() -1);

	sw->WriteLine("作業開始\t" + begin->begin_date.ToString());
	sw->WriteLine("作業終了\t" + finish->begin_date.ToString());
	for (int i = 0; i < event_names->Length; i++){
		if (event_names[i]->CompareTo("退勤")){
//			sw->WriteLine(event_names[i] + "\t" + spans[i].ToString("hh:mm"));
			sw->WriteLine(event_names[i] + "\t" + spans[i].ToString());
		}
	}

	sw->Close();

//	Diagnostics::Process::Start(export_filename);
	Diagnostics::Process::Start(L"kintai.vbs", export_filename);
	rm->ClearEvents();
	this->Close();
}
private: System::Void JobNameTextBox_KeyPress(System::Object^  sender, System::Windows::Forms::KeyPressEventArgs^  e) {
	
	if ((e->KeyChar).Equals((wchar_t)System::Windows::Forms::Keys::Enter)){
		register_button_Click(nullptr, nullptr);
	}
}
};
}
