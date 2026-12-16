#pragma once

#include "ViewerForm.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace GUIDevelop {

	/// <summary>
	/// SumUpControl の概要
	/// </summary>
	public ref class SumUpControl : public System::Windows::Forms::UserControl
	{
	public:
		SumUpControl(void)
		{
			InitializeComponent();
			//
			//TODO: ここにコンストラクター コードを追加します
			//
		}

	protected:
		/// <summary>
		/// 使用中のリソースをすべてクリーンアップします。
		/// </summary>
		~SumUpControl()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DateTimePicker^  dateTimePicker1;
	protected:
	private: System::Windows::Forms::Label^  Since_label;
	private: System::Windows::Forms::Label^  Until_label;
	private: System::Windows::Forms::DateTimePicker^  dateTimePicker2;
	private: System::Windows::Forms::Button^  SumUp_button1;

	private:
		/// <summary>
		/// 必要なデザイナー変数です。
		/// </summary>
		System::ComponentModel::Container ^components;

	public:
		property RecordManager ^Record;
#pragma region Windows Form Designer generated code
		/// <summary>
		/// デザイナー サポートに必要なメソッドです。このメソッドの内容を
		/// コード エディターで変更しないでください。
		/// </summary>
		void InitializeComponent(void)
		{
			this->dateTimePicker1 = (gcnew System::Windows::Forms::DateTimePicker());
			this->Since_label = (gcnew System::Windows::Forms::Label());
			this->Until_label = (gcnew System::Windows::Forms::Label());
			this->dateTimePicker2 = (gcnew System::Windows::Forms::DateTimePicker());
			this->SumUp_button1 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// dateTimePicker1
			// 
			this->dateTimePicker1->Location = System::Drawing::Point(62, 3);
			this->dateTimePicker1->Name = L"dateTimePicker1";
			this->dateTimePicker1->Size = System::Drawing::Size(117, 24);
			this->dateTimePicker1->TabIndex = 0;
			// 
			// Since_label
			// 
			this->Since_label->AutoSize = true;
			this->Since_label->Location = System::Drawing::Point(10, 6);
			this->Since_label->Name = L"Since_label";
			this->Since_label->Size = System::Drawing::Size(37, 17);
			this->Since_label->TabIndex = 1;
			this->Since_label->Text = L"Since";
			// 
			// Until_label
			// 
			this->Until_label->AutoSize = true;
			this->Until_label->Location = System::Drawing::Point(10, 41);
			this->Until_label->Name = L"Until_label";
			this->Until_label->Size = System::Drawing::Size(33, 17);
			this->Until_label->TabIndex = 2;
			this->Until_label->Text = L"Until";
			// 
			// dateTimePicker2
			// 
			this->dateTimePicker2->Location = System::Drawing::Point(62, 39);
			this->dateTimePicker2->Name = L"dateTimePicker2";
			this->dateTimePicker2->Size = System::Drawing::Size(117, 24);
			this->dateTimePicker2->TabIndex = 3;
			// 
			// SumUp_button1
			// 
			this->SumUp_button1->Location = System::Drawing::Point(108, 82);
			this->SumUp_button1->Name = L"SumUp_button1";
			this->SumUp_button1->Size = System::Drawing::Size(71, 27);
			this->SumUp_button1->TabIndex = 4;
			this->SumUp_button1->Text = L"Sum Up";
			this->SumUp_button1->UseVisualStyleBackColor = true;
			this->SumUp_button1->Click += gcnew System::EventHandler(this, &SumUpControl::SumUp_button1_Click);
			// 
			// SumUpControl
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 17);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->SumUp_button1);
			this->Controls->Add(this->dateTimePicker2);
			this->Controls->Add(this->Until_label);
			this->Controls->Add(this->Since_label);
			this->Controls->Add(this->dateTimePicker1);
			this->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->Margin = System::Windows::Forms::Padding(3, 5, 3, 5);
			this->Name = L"SumUpControl";
			this->Size = System::Drawing::Size(190, 124);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void SumUp_button1_Click(System::Object^  sender, System::EventArgs^  e);

};
}
