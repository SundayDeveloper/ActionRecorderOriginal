#pragma once

namespace ActionRecorder {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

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
			event_file_name = "database.txt";
			rm = gcnew RecordManager;
			rm->LoadEventFile(event_file_name);

			inputControl1->Record = rm;
			sumUpControl1->Record = rm;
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

			rm->SaveEventFile(event_file_name);
		}
	private: GUIDevelop::InputControl^  inputControl1;
	private: GUIDevelop::SumUpControl^  sumUpControl1;
	protected:

	private:
		/// <summary>
		/// 必要なデザイナー変数です。
		/// </summary>
		System::ComponentModel::Container ^components;
		RecordManager ^rm;


			 String ^event_file_name;
#pragma region Windows Form Designer generated code
		/// <summary>
		/// デザイナー サポートに必要なメソッドです。このメソッドの内容を
		/// コード エディターで変更しないでください。
		/// </summary>
		void InitializeComponent(void)
		{
			this->inputControl1 = (gcnew GUIDevelop::InputControl());
			this->sumUpControl1 = (gcnew GUIDevelop::SumUpControl());
			this->SuspendLayout();
			// 
			// inputControl1
			// 
			this->inputControl1->BackColor = System::Drawing::SystemColors::Control;
			this->inputControl1->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel,
				static_cast<System::Byte>(128)));
			this->inputControl1->Location = System::Drawing::Point(21, 14);
			this->inputControl1->Margin = System::Windows::Forms::Padding(2, 5, 2, 5);
			this->inputControl1->Name = L"inputControl1";
			this->inputControl1->Record = nullptr;
			this->inputControl1->Size = System::Drawing::Size(242, 72);
			this->inputControl1->TabIndex = 0;
			// 
			// sumUpControl1
			// 
			this->sumUpControl1->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->sumUpControl1->Location = System::Drawing::Point(100, 95);
			this->sumUpControl1->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->sumUpControl1->Name = L"sumUpControl1";
			this->sumUpControl1->Record = nullptr;
			this->sumUpControl1->Size = System::Drawing::Size(163, 109);
			this->sumUpControl1->TabIndex = 1;
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 12);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(284, 201);
			this->Controls->Add(this->sumUpControl1);
			this->Controls->Add(this->inputControl1);
			this->Name = L"MainForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Action Recorder";
			this->TopMost = true;
			this->ResumeLayout(false);

		}
#pragma endregion
	};
}
