using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Text;
using System.Windows.Forms;

namespace TimerRecorder
{
    public partial class MainForm : Form
    {
        private readonly List<Button> userButtonList = new List<Button>();
        private readonly RecordManager job;
        private readonly RecordManager rm;

        public MainForm()
        {
            InitializeComponent();

            userButtonList.Add(LeaveButton);
            userButtonList.Add(RestButton);

            RestButton.Click += RegistEvent;
            LeaveButton.Click += LeaveOffice;

            RestButton.ContextMenu = new ContextMenu();
            MenuItem menuItem = new MenuItem
            {
                Name = RestButton.Text,
                Text = "時間を指定して登録"
            };
            RestButton.ContextMenu.MenuItems.Add(menuItem);
            menuItem.Click += AddMenuClick;

            job = new RecordManager();
            LoadJobNames();

            rm = new RecordManager();
            rm.LoadEventFile("eventdata.txt");
        }

        protected override void OnFormClosed(FormClosedEventArgs e)
        {
            SaveJobNames();
            rm.SaveEventFile("eventdata.txt");
            base.OnFormClosed(e);
        }

        private void AddButton(string jobName)
        {
            const int yIncrement = 26;
            Button newButton = new Button
            {
                Location = new Point(16, 22),
                Name = jobName,
                Size = LeaveButton.Size,
                TabIndex = 1,
                Text = jobName,
                UseVisualStyleBackColor = true
            };
            newButton.Click += RegistEvent;

            newButton.ContextMenu = new ContextMenu();
            MenuItem deleteMenuItem = new MenuItem
            {
                Name = jobName,
                Text = "削除"
            };
            newButton.ContextMenu.MenuItems.Add(deleteMenuItem);
            deleteMenuItem.Click += DeleteMenuClick;

            MenuItem addMenuItem = new MenuItem
            {
                Name = jobName,
                Text = "時間を指定して登録"
            };
            newButton.ContextMenu.MenuItems.Add(addMenuItem);
            addMenuItem.Click += AddMenuClick;

            JobButtonGroupBox.SuspendLayout();
            JobRegisterGroupBox.SuspendLayout();
            SuspendLayout();
            Height += yIncrement;
            JobButtonGroupBox.Height += yIncrement;
            JobRegisterGroupBox.Top += yIncrement;
            foreach (Button button in userButtonList)
            {
                button.Top += yIncrement;
            }
            JobButtonGroupBox.Controls.Add(newButton);
            JobButtonGroupBox.ResumeLayout(false);
            JobRegisterGroupBox.ResumeLayout(false);
            JobRegisterGroupBox.PerformLayout();
            ResumeLayout(false);

            userButtonList.Add(newButton);
            int count = userButtonList.Count;
            userButtonList[0].TabIndex = count - 1;
            userButtonList[1].TabIndex = count - 2;
            for (int i = 2; i < count; i++)
            {
                userButtonList[i].TabIndex = count - i - 1;
            }
        }

        private void register_button_Click(object sender, EventArgs e)
        {
            string jobName = JobNameTextBox.Text.Trim();
            if (jobName.Length == 0)
            {
                MessageBox.Show("ジョブ名欄が未記入です。");
                return;
            }

            foreach (Button button in userButtonList)
            {
                if (button.Text == jobName)
                {
                    MessageBox.Show("ジョブ名" + jobName + "は登録済みです。");
                    return;
                }
            }

            job.AddEvent(jobName);
            AddButton(jobName);
        }

        private void DeleteMenuClick(object sender, EventArgs e)
        {
            MenuItem menuItem = (MenuItem)sender;
            if (MessageBox.Show(
                    "本当に" + menuItem.Name + "ボタンを削除しますか?",
                    "確認",
                    MessageBoxButtons.YesNoCancel) != DialogResult.Yes)
            {
                return;
            }

            const int yIncrement = -26;
            JobButtonGroupBox.SuspendLayout();
            JobRegisterGroupBox.SuspendLayout();
            SuspendLayout();
            Height += yIncrement;
            JobButtonGroupBox.Height += yIncrement;
            JobRegisterGroupBox.Top += yIncrement;

            int removeIndex = -1;
            for (int i = 0; i < userButtonList.Count; i++)
            {
                Button button = userButtonList[i];
                if (button.Name == menuItem.Name)
                {
                    removeIndex = i;
                    button.Visible = false;
                    continue;
                }

                button.Top += yIncrement;
            }

            JobButtonGroupBox.ResumeLayout(false);
            JobRegisterGroupBox.ResumeLayout(false);
            JobRegisterGroupBox.PerformLayout();
            ResumeLayout(false);

            if (removeIndex >= 0)
            {
                userButtonList.RemoveAt(removeIndex);
            }
        }

        private void AddMenuClick(object sender, EventArgs e)
        {
            MenuItem menuItem = (MenuItem)sender;
            using (InputDateTimeForm form = new InputDateTimeForm())
            {
                if (form.ShowDialog() != DialogResult.OK)
                {
                    return;
                }

                if (MessageBox.Show(
                        "本当に" + menuItem.Name + "を" + form.dateTimePicker1.Value + "に追加しますか?",
                        "確認",
                        MessageBoxButtons.YesNo) != DialogResult.Yes)
                {
                    return;
                }

                rm.AddEvent(menuItem.Name, form.dateTimePicker1.Value);
                rm.SaveEventFile("eventdata.txt");
            }
        }

        private void LoadJobNames()
        {
            const string filename = "jobnames.txt";
            if (!File.Exists(filename))
            {
                return;
            }

            job.LoadEventFile(filename);
            foreach (string eventName in job.GetEventName())
            {
                AddButton(eventName);
            }
        }

        private void SaveJobNames()
        {
            const string filename = "jobnames.txt";
            job.ClearEvents();
            DateTime now = DateTime.Now;
            for (int i = 2; i < userButtonList.Count; i++)
            {
                Button button = userButtonList[i];
                job.AddEvent(button.Text, now.AddMinutes(i));
            }
            job.SaveEventFile(filename);
        }

        private void RegistEvent(object sender, EventArgs e)
        {
            Button button = (Button)sender;
            int lastEventIndex = rm.GetNumberOfEvents() - 1;
            RecordManager.Event lastEvent;
            TimeSpan accumulatedSpan;
            TimeSpan temporarySpan;
            string confirmationMessage = "本当に" + button.Text + "を開始しますか?";

            if (lastEventIndex >= 0)
            {
                lastEvent = rm.GetEvent(lastEventIndex);
                temporarySpan = DateTime.Now.Subtract(lastEvent.BeginDate);
                temporarySpan = new TimeSpan(temporarySpan.Days, temporarySpan.Hours, temporarySpan.Minutes, 0);
                accumulatedSpan = rm.GetSpan(lastEvent.Name);
                accumulatedSpan = accumulatedSpan.Add(temporarySpan);
                Console.WriteLine(accumulatedSpan);
                accumulatedSpan = new TimeSpan(accumulatedSpan.Days, accumulatedSpan.Hours, accumulatedSpan.Minutes, 0);
                Console.WriteLine(accumulatedSpan);
                Console.WriteLine();
                confirmationMessage += "\n\n現在のジョブ: " + lastEvent.Name + "\n"
                    + "経過時間: " + temporarySpan + "\n"
                    + "合計時間: " + accumulatedSpan;
            }

            if (MessageBox.Show(confirmationMessage, "確認", MessageBoxButtons.YesNo) != DialogResult.Yes)
            {
                return;
            }

            rm.AddEvent(button.Text);
            rm.SaveEventFile("eventdata.txt");
        }

        private void LeaveOffice(object sender, EventArgs e)
        {
            Button button = (Button)sender;
            if (MessageBox.Show("本当に退勤しますか?", "確認", MessageBoxButtons.YesNo) != DialogResult.Yes)
            {
                return;
            }

            if (MessageBox.Show("本当ですね?", "退勤確認", MessageBoxButtons.YesNo) != DialogResult.Yes)
            {
                return;
            }

            rm.AddEvent(button.Text);
            string[] eventNames = rm.GetEventName();
            TimeSpan[] spans = new TimeSpan[eventNames.Length];
            for (int i = 0; i < eventNames.Length; i++)
            {
                spans[i] = rm.GetSpan(eventNames[i]);
            }

            DateTime now = rm.GetEvent(0).BeginDate;
            string summaryFilename = "summary" + now.ToString("yyyyMMdd") + ".txt";
            using (StreamWriter writer = new StreamWriter(summaryFilename, false, Encoding.Unicode))
            {
                RecordManager.Event begin = rm.GetEvent(0);
                RecordManager.Event finish = rm.GetEvent(rm.GetNumberOfEvents() - 1);
                writer.WriteLine("作業開始\t" + begin.BeginDate);
                writer.WriteLine("作業終了\t" + finish.BeginDate);
                for (int i = 0; i < eventNames.Length; i++)
                {
                    if (eventNames[i] != "退勤")
                    {
                        writer.WriteLine(eventNames[i] + "\t" + spans[i]);
                    }
                }
            }

            string eventFilename = "eventdata" + now.ToString("yyyyMMdd") + ".txt";
            rm.SaveEventFile(eventFilename);

            MoveToDataDirectory(summaryFilename, now);
            MoveToDataDirectory(eventFilename, now);


            rm.ClearEvents();
            Close();
        }

        private void MoveToDataDirectory(string filename, DateTime date)
        {
            string directory = Path.Combine("data", date.ToString("yyyy"), date.ToString("MM"));
            string destination = Path.Combine(directory, filename);
            if (File.Exists(destination))
            {
                return;
            }

            Directory.CreateDirectory(directory);
            File.Move(filename, destination);
        }

        private void JobNameTextBox_KeyPress(object sender, KeyPressEventArgs e)
        {
            if (e.KeyChar == (char)Keys.Enter)
            {
                register_button_Click(null, null);
            }
        }
    }
}
