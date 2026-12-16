namespace TimerRecorder
{
    partial class MainForm
    {
        private System.ComponentModel.IContainer components = null;
        private System.Windows.Forms.Button register_button;
        private System.Windows.Forms.GroupBox JobButtonGroupBox;
        private System.Windows.Forms.TextBox JobNameTextBox;
        private System.Windows.Forms.GroupBox JobRegisterGroupBox;
        private System.Windows.Forms.Button LeaveButton;
        private System.Windows.Forms.Button RestButton;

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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(MainForm));
            this.register_button = new System.Windows.Forms.Button();
            this.JobButtonGroupBox = new System.Windows.Forms.GroupBox();
            this.LeaveButton = new System.Windows.Forms.Button();
            this.RestButton = new System.Windows.Forms.Button();
            this.JobNameTextBox = new System.Windows.Forms.TextBox();
            this.JobRegisterGroupBox = new System.Windows.Forms.GroupBox();
            this.JobButtonGroupBox.SuspendLayout();
            this.JobRegisterGroupBox.SuspendLayout();
            this.SuspendLayout();
            //
            // register_button
            //
            this.register_button.Location = new System.Drawing.Point(335, 60);
            this.register_button.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.register_button.Name = "register_button";
            this.register_button.Size = new System.Drawing.Size(61, 25);
            this.register_button.TabIndex = 1;
            this.register_button.Text = "登録";
            this.register_button.UseVisualStyleBackColor = true;
            this.register_button.Click += new System.EventHandler(this.register_button_Click);
            //
            // JobButtonGroupBox
            //
            this.JobButtonGroupBox.Controls.Add(this.LeaveButton);
            this.JobButtonGroupBox.Controls.Add(this.RestButton);
            this.JobButtonGroupBox.Location = new System.Drawing.Point(15, 23);
            this.JobButtonGroupBox.Name = "JobButtonGroupBox";
            this.JobButtonGroupBox.Size = new System.Drawing.Size(417, 90);
            this.JobButtonGroupBox.TabIndex = 2;
            this.JobButtonGroupBox.TabStop = false;
            this.JobButtonGroupBox.Text = "記録ボタン";
            //
            // LeaveButton
            //
            this.LeaveButton.Location = new System.Drawing.Point(16, 48);
            this.LeaveButton.Name = "LeaveButton";
            this.LeaveButton.Size = new System.Drawing.Size(382, 23);
            this.LeaveButton.TabIndex = 1;
            this.LeaveButton.Text = "退勤";
            this.LeaveButton.UseVisualStyleBackColor = true;
            //
            // RestButton
            //
            this.RestButton.Location = new System.Drawing.Point(16, 22);
            this.RestButton.Name = "RestButton";
            this.RestButton.Size = new System.Drawing.Size(382, 23);
            this.RestButton.TabIndex = 0;
            this.RestButton.Text = "休憩";
            this.RestButton.UseVisualStyleBackColor = true;
            //
            // JobNameTextBox
            //
            this.JobNameTextBox.Location = new System.Drawing.Point(14, 24);
            this.JobNameTextBox.Name = "JobNameTextBox";
            this.JobNameTextBox.Size = new System.Drawing.Size(382, 25);
            this.JobNameTextBox.TabIndex = 0;
            this.JobNameTextBox.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.JobNameTextBox_KeyPress);
            //
            // JobRegisterGroupBox
            //
            this.JobRegisterGroupBox.Controls.Add(this.JobNameTextBox);
            this.JobRegisterGroupBox.Controls.Add(this.register_button);
            this.JobRegisterGroupBox.Location = new System.Drawing.Point(17, 120);
            this.JobRegisterGroupBox.Name = "JobRegisterGroupBox";
            this.JobRegisterGroupBox.Size = new System.Drawing.Size(415, 92);
            this.JobRegisterGroupBox.TabIndex = 4;
            this.JobRegisterGroupBox.TabStop = false;
            this.JobRegisterGroupBox.Text = "ジョブ登録";
            //
            // MainForm
            //
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 18F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(468, 225);
            this.Controls.Add(this.JobRegisterGroupBox);
            this.Controls.Add(this.JobButtonGroupBox);
            this.Font = new System.Drawing.Font("メイリオ", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Pixel);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Margin = new System.Windows.Forms.Padding(2, 5, 2, 5);
            this.Name = "MainForm";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
            this.Text = "勤怠ぽちっと記録くん";
            this.JobButtonGroupBox.ResumeLayout(false);
            this.JobRegisterGroupBox.ResumeLayout(false);
            this.JobRegisterGroupBox.PerformLayout();
            this.ResumeLayout(false);
        }
    }
}
