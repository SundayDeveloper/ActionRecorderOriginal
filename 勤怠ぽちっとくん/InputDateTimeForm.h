#pragma once

namespace 勤怠ぽちっとくん {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// InputDateTimeForm の概要
	/// </summary>
	public ref class InputDateTimeForm : public System::Windows::Forms::Form
	{
	public:
		InputDateTimeForm(void)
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
		~InputDateTimeForm()
		{
			if (components)
			{
				delete components;
			}
		}
	public: System::Windows::Forms::DateTimePicker^  dateTimePicker1;
	private: System::Windows::Forms::Button^  register_button;
	private: System::Windows::Forms::Button^  canecel_button;


	protected:

	private:
		/// <summary>
		/// 必要なデザイナー変数です。
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// デザイナー サポートに必要なメソッドです。このメソッドの内容を
		/// コード エディターで変更しないでください。
		/// </summary>
		void InitializeComponent(void)
		{
			this->dateTimePicker1 = (gcnew System::Windows::Forms::DateTimePicker());
			this->register_button = (gcnew System::Windows::Forms::Button());
			this->canecel_button = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// dateTimePicker1
			// 
			this->dateTimePicker1->CustomFormat = L"yyyy/M/d H:m:s";
			this->dateTimePicker1->Format = System::Windows::Forms::DateTimePickerFormat::Custom;
			this->dateTimePicker1->Location = System::Drawing::Point(12, 12);
			this->dateTimePicker1->Name = L"dateTimePicker1";
			this->dateTimePicker1->Size = System::Drawing::Size(170, 25);
			this->dateTimePicker1->TabIndex = 0;
			this->dateTimePicker1->ValueChanged += gcnew System::EventHandler(this, &InputDateTimeForm::dateTimePicker1_ValueChanged);
			// 
			// register_button
			// 
			this->register_button->Location = System::Drawing::Point(12, 49);
			this->register_button->Name = L"register_button";
			this->register_button->Size = System::Drawing::Size(75, 23);
			this->register_button->TabIndex = 1;
			this->register_button->Text = L"登録";
			this->register_button->UseVisualStyleBackColor = true;
			this->register_button->Click += gcnew System::EventHandler(this, &InputDateTimeForm::button1_Click);
			// 
			// canecel_button
			// 
			this->canecel_button->Location = System::Drawing::Point(95, 49);
			this->canecel_button->Name = L"canecel_button";
			this->canecel_button->Size = System::Drawing::Size(87, 23);
			this->canecel_button->TabIndex = 2;
			this->canecel_button->Text = L"キャンセル";
			this->canecel_button->UseVisualStyleBackColor = true;
			this->canecel_button->Click += gcnew System::EventHandler(this, &InputDateTimeForm::canecel_button_Click);
			// 
			// InputDateTimeForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 18);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(198, 84);
			this->Controls->Add(this->canecel_button);
			this->Controls->Add(this->register_button);
			this->Controls->Add(this->dateTimePicker1);
			this->Font = (gcnew System::Drawing::Font(L"メイリオ", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->Name = L"InputDateTimeForm";
			this->RightToLeftLayout = true;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Tag = L"";
			this->Text = L"時刻を設定";
			this->ResumeLayout(false);

		}
#pragma endregion


	private: System::Void button1_Click(System::Object^  sender, System::EventArgs^  e) {
		this->DialogResult = System::Windows::Forms::DialogResult::OK;
		this->Close();
	}
	private: System::Void canecel_button_Click(System::Object^  sender, System::EventArgs^  e) {
		this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
		this->Close();
	}
	public: System::Void dateTimePicker1_ValueChanged(System::Object^  sender, System::EventArgs^  e) {
	}
};
}
