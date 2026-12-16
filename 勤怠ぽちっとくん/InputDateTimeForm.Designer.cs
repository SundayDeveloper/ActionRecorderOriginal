namespace TimerRecorder
{
    partial class InputDateTimeForm
    {
        private System.ComponentModel.IContainer components = null;
        public System.Windows.Forms.DateTimePicker dateTimePicker1;
        private System.Windows.Forms.Button register_button;
        private System.Windows.Forms.Button canecel_button;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        private void InitializeComponent()
        {
            this.dateTimePicker1 = new System.Windows.Forms.DateTimePicker();
            this.register_button = new System.Windows.Forms.Button();
            this.canecel_button = new System.Windows.Forms.Button();
            this.SuspendLayout();
            //
            // dateTimePicker1
            //
            this.dateTimePicker1.CustomFormat = "yyyy/M/d H:m:s";
            this.dateTimePicker1.Format = System.Windows.Forms.DateTimePickerFormat.Custom;
            this.dateTimePicker1.Location = new System.Drawing.Point(12, 12);
            this.dateTimePicker1.Name = "dateTimePicker1";
            this.dateTimePicker1.Size = new System.Drawing.Size(170, 25);
            this.dateTimePicker1.TabIndex = 0;
            this.dateTimePicker1.ValueChanged += new System.EventHandler(this.dateTimePicker1_ValueChanged);
            //
            // register_button
            //
            this.register_button.Location = new System.Drawing.Point(12, 49);
            this.register_button.Name = "register_button";
            this.register_button.Size = new System.Drawing.Size(75, 23);
            this.register_button.TabIndex = 1;
            this.register_button.Text = "登録";
            this.register_button.UseVisualStyleBackColor = true;
            this.register_button.Click += new System.EventHandler(this.button1_Click);
            //
            // canecel_button
            //
            this.canecel_button.Location = new System.Drawing.Point(95, 49);
            this.canecel_button.Name = "canecel_button";
            this.canecel_button.Size = new System.Drawing.Size(87, 23);
            this.canecel_button.TabIndex = 2;
            this.canecel_button.Text = "キャンセル";
            this.canecel_button.UseVisualStyleBackColor = true;
            this.canecel_button.Click += new System.EventHandler(this.canecel_button_Click);
            //
            // InputDateTimeForm
            //
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 18F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(198, 84);
            this.Controls.Add(this.canecel_button);
            this.Controls.Add(this.register_button);
            this.Controls.Add(this.dateTimePicker1);
            this.Font = new System.Drawing.Font("メイリオ", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Pixel);
            this.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.Name = "InputDateTimeForm";
            this.RightToLeftLayout = true;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Tag = "";
            this.Text = "時刻を設定";
            this.ResumeLayout(false);
        }
    }
}
