#pragma once

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;


namespace GUIDevelop {

	/// <summary>
	/// ViewerComponent の概要
	/// </summary>
	public ref class ViewerComponent : public System::Windows::Forms::UserControl
	{
	public:
		ViewerComponent(void)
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
		~ViewerComponent()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^  result_textBox;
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
			this->result_textBox = (gcnew System::Windows::Forms::TextBox());
			this->SuspendLayout();
			// 
			// result_textBox
			// 
			this->result_textBox->BackColor = System::Drawing::SystemColors::Window;
			this->result_textBox->Location = System::Drawing::Point(35, 15);
			this->result_textBox->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->result_textBox->Multiline = true;
			this->result_textBox->Name = L"result_textBox";
			this->result_textBox->ReadOnly = true;
			this->result_textBox->ScrollBars = System::Windows::Forms::ScrollBars::Horizontal;
			this->result_textBox->Size = System::Drawing::Size(230, 270);
			this->result_textBox->TabIndex = 0;
			// 
			// ViewerComponent
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 17);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->result_textBox);
			this->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->Name = L"ViewerComponent";
			this->Size = System::Drawing::Size(300, 300);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	public: System::Void PrintSummary(::RecordManager ^Record, DateTime begin_date, DateTime end_date);
	};
}
