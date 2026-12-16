#pragma once

namespace ActionRecorder {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// ViewerForm の概要
	/// </summary>
	public ref class ViewerForm : public System::Windows::Forms::Form
	{
	public:
		ViewerForm(void)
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
		~ViewerForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: GUIDevelop::ViewerComponent^  viewerComponent1;
	protected:

	private:
		/// <summary>
		/// 必要なデザイナー変数です。
		/// </summary>
		System::ComponentModel::Container ^components;
	public:
		property ::RecordManager ^Record;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// デザイナー サポートに必要なメソッドです。このメソッドの内容を
		/// コード エディターで変更しないでください。
		/// </summary>
		void InitializeComponent(void)
		{
			this->viewerComponent1 = (gcnew GUIDevelop::ViewerComponent());
			this->SuspendLayout();
			// 
			// viewerComponent1
			// 
			this->viewerComponent1->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->viewerComponent1->Location = System::Drawing::Point(0, 0);
			this->viewerComponent1->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->viewerComponent1->Name = L"viewerComponent1";
			this->viewerComponent1->Record = nullptr;
			this->viewerComponent1->Size = System::Drawing::Size(300, 300);
			this->viewerComponent1->TabIndex = 0;
			// 
			// ViewerForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 17);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(304, 297);
			this->Controls->Add(this->viewerComponent1);
			this->Font = (gcnew System::Drawing::Font(L"メイリオ", 10.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel));
			this->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->Name = L"ViewerForm";
			this->Text = L"Record Summary";
			this->ResumeLayout(false);

		}
#pragma endregion
	public: System::Void PrintSummary(DateTime begin_date, DateTime end_date);
	};
}
