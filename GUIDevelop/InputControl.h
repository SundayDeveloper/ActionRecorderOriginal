#pragma once

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace GUIDevelop {

	/// <summary>
	/// InputControl の概要
	/// </summary>
	public ref class InputControl : public System::Windows::Forms::UserControl
	{
	public:
		InputControl(void)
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
		~InputControl()
		{
			if (components)
			{
				delete components;
			}
		}
	protected: System::Windows::Forms::ComboBox^  EventName_comboBox;
	protected: System::Windows::Forms::Button^  Apply_button;
	private: System::ComponentModel::IContainer^  components;
	protected:
	private: System::Windows::Forms::ErrorProvider^  errorProvider1;

	private:
		/// <summary>
		/// 必要なデザイナー変数です。
		/// </summary>

		::RecordManager ^record;
	public:
		property ::RecordManager ^Record {
			RecordManager^ get(){ return record; };
			
			System::Void set(::RecordManager ^record_in){
				record = record_in;
				UpdateEventNameComboBox();
			}
		};

#pragma region Windows Form Designer generated code
		/// <summary>
		/// デザイナー サポートに必要なメソッドです。このメソッドの内容を
		/// コード エディターで変更しないでください。
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->EventName_comboBox = (gcnew System::Windows::Forms::ComboBox());
			this->Apply_button = (gcnew System::Windows::Forms::Button());
			this->errorProvider1 = (gcnew System::Windows::Forms::ErrorProvider(this->components));
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->errorProvider1))->BeginInit();
			this->SuspendLayout();
			// 
			// EventName_comboBox
			// 
			this->EventName_comboBox->FormattingEnabled = true;
			this->EventName_comboBox->Location = System::Drawing::Point(2, 5);
			this->EventName_comboBox->Margin = System::Windows::Forms::Padding(2, 5, 2, 5);
			this->EventName_comboBox->Name = L"EventName_comboBox";
			this->EventName_comboBox->Size = System::Drawing::Size(233, 25);
			this->EventName_comboBox->TabIndex = 0;
			this->EventName_comboBox->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &InputControl::EventName_comboBox_KeyDown);
			// 
			// Apply_button
			// 
			this->Apply_button->Location = System::Drawing::Point(174, 40);
			this->Apply_button->Margin = System::Windows::Forms::Padding(5);
			this->Apply_button->Name = L"Apply_button";
			this->Apply_button->Size = System::Drawing::Size(61, 24);
			this->Apply_button->TabIndex = 1;
			this->Apply_button->Text = L"Apply";
			this->Apply_button->UseMnemonic = false;
			this->Apply_button->UseVisualStyleBackColor = true;
			this->Apply_button->Click += gcnew System::EventHandler(this, &InputControl::Apply_button_Click);
			// 
			// errorProvider1
			// 
			this->errorProvider1->ContainerControl = this;
			// 
			// InputControl
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 17);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::Control;
			this->Controls->Add(this->Apply_button);
			this->Controls->Add(this->EventName_comboBox);
			this->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel,
				static_cast<System::Byte>(128)));
			this->Margin = System::Windows::Forms::Padding(2, 5, 2, 5);
			this->Name = L"InputControl";
			this->Size = System::Drawing::Size(242, 72);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->errorProvider1))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void UpdateEventNameComboBox();
	private: System::Void Apply_button_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void EventName_comboBox_KeyDown(System::Object^  sender, System::Windows::Forms::KeyEventArgs^  e);
	};
}
