using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO.Ports;
using System.Linq;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using System.Windows.Threading;
using static System.Net.WebRequestMethods;

namespace ServoAdjusterLogger
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        private uint PortNo { set; get; }
        private string PortName
        {
            get
            {
                return string.Format("COM{0:d}", PortNo);
            }
        }
        public static SerialPort serialPort;
        int [] Baudrate = { 9600, 19200, 38400, 115200, 230400};

        DispatcherTimer tmrUpdateForm = new DispatcherTimer();
        DispatcherTimer tmrScanPort = new DispatcherTimer();

        Telemetries tele = new Telemetries();

        
        byte[] FromToNumbers = new byte[] { 0, 15, 30, 45, 60, 75, 90, 105, 120, 135, 150, 165, 180, };

        AngleUpdate M1Angle;
        AngleUpdate M2Angle;
        
        bool flgExit = false;

        public MainWindow()
        {
            InitializeComponent();


            M1Angle = new AngleUpdate(0);
            this.gcMotor1Angle.DataContext = M1Angle;

            M2Angle = new AngleUpdate(0);
            this.gcMotor2Angle.DataContext = M2Angle;

            string evtDatetime = string.Format("{0:yyyy-MM-dd HH:mm:ss}", DateTime.Now);
        }
        private void Window_SizeChanged(object sender, SizeChangedEventArgs e)
        {
            //spTitle.Width = e.NewSize.Width;
            //spTitle.Margin = new Thickness(e.NewSize.Width / 2 - spTitle.Width / 2, 10, 0, 0);
        }

        private void Window_Loaded(object sender, RoutedEventArgs e)
        {
            tmrUpdateForm.Tick += UpdateForm_Tick;
            tmrUpdateForm.Interval = new TimeSpan(0, 0, 0, 0, 300);

            tmrScanPort.Tick += ScanPort_Tick;
            tmrScanPort.Interval = new TimeSpan(0, 0, 0, 0, 50);

            init();

            lstLog.ItemsSource = Telemetries.Logs;
        }
        protected override void OnClosing(CancelEventArgs e)
        {
            base.OnClosing(e);
            if (!flgExit)
            {
                MessageBoxResult res = MessageBox.Show("Are you sure to EXIT ?", "Sure?", MessageBoxButton.YesNo, MessageBoxImage.Question, MessageBoxResult.No);
                if (res == MessageBoxResult.Yes)
                {
                    Application.Current.Shutdown();
                    return;
                    //for (int i = 0; i < Application.Current.Windows.Count-1; i++)
                    //{
                    //    Application.Current.Windows[i].Close();
                    //}
                }
                e.Cancel = true;
            }
            Application.Current.Shutdown();
        }

        private void MenuItem_Click(object sender, RoutedEventArgs e)
        {
            switch (((MenuItem)sender).Name)
            {
                case "mnuItemClearLogs": lock (Telemetries.Logs) { Telemetries.Logs.Clear(); } break;
            }
        }

        private void ScanPort_Tick(object sender, EventArgs e)
        {
            if (serialPort == null || !serialPort.IsOpen) { return; }
            Telemetries.ScanPort();
        }

        private void UpdateForm_Tick(object sender, EventArgs e)
        {
            if (serialPort == null || !serialPort.IsOpen) { return; }
            if (Telemetries.ServoAdjusterBoard.MOTORS_SUPPLY_STATUS_UpdateTime > 0)
            {
                switch (Telemetries.ServoAdjusterBoard.MOTORS_SUPPLY_STATUS)
                {
                    case false:
                        btnSupplyOnOff.Content = "Turned OFF Supply";
                        btnSupplyOnOff.Background = new SolidColorBrush(Color.FromRgb(255, 10, 10));

                        txtM1ID.IsEnabled /*   */= txtM1MinDegree.IsEnabled =
                        txtM1MaxDegree.IsEnabled = txtM1MaxCurrent.IsEnabled =
                        txtM2ID.IsEnabled /*   */= txtM2MinDegree.IsEnabled =
                        txtM2MaxDegree.IsEnabled = txtM2MaxCurrent.IsEnabled = true;
                        break;

                    case true:
                        btnSupplyOnOff.Content = "Turned ON Supply";
                        btnSupplyOnOff.Background = new SolidColorBrush(Color.FromRgb(10, 255, 10));
                        txtM1ID.Text/*    */= string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor01.ID);
                        txtM1MinDegree.Text = string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor01.MIN_DEGREE);
                        txtM1MaxDegree.Text = string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor01.MAX_DEGREE);
                        txtM1MaxCurrent.Text = string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor01.MAX_CURRENT);
                        txtM2ID.Text/*    */= string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor02.ID);
                        txtM2MinDegree.Text = string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor02.MIN_DEGREE);
                        txtM2MaxDegree.Text = string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor02.MAX_DEGREE);
                        txtM2MaxCurrent.Text = string.Format("{0}", Telemetries.ServoAdjusterBoard.Motor02.MAX_CURRENT);

                        lblVBat.Content = string.Format("{0:00.000} V", (float)Telemetries.ServoAdjusterBoard.MOTORS_VBAT_VALUE / 1000);
                        
                        lblCurent.Content = 
                            ((float)Telemetries.ServoAdjusterBoard.MOTORS_CURRENT_VALUE / 1000) < 1 ?
                            string.Format("{0:000} mA", (float)Telemetries.ServoAdjusterBoard.MOTORS_CURRENT_VALUE) :
                            string.Format("{0:00.00} A", (float)Telemetries.ServoAdjusterBoard.MOTORS_CURRENT_VALUE / 1000);
                        
                        lblVoltage.Content = string.Format("{0:00.000} V", (float)Telemetries.ServoAdjusterBoard.MOTORS_VOLTAGE_VALUE / 1000);

                        M1Angle = new AngleUpdate(Telemetries.ServoAdjusterBoard.Motor01.NOW_DEGREE);
                        this.gcMotor1Angle.DataContext = M1Angle;

                        M2Angle = new AngleUpdate(Telemetries.ServoAdjusterBoard.Motor02.NOW_DEGREE);
                        this.gcMotor2Angle.DataContext = M2Angle;

                        //M1Angle.Score = Telemetries.ServoAdjusterBoard.Motor01.NOW_DEGREE;
                        //M2Angle.Score = Telemetries.ServoAdjusterBoard.Motor02.NOW_DEGREE;

                        txtM1ID.IsEnabled /*   */= txtM1MinDegree.IsEnabled =
                        txtM1MaxDegree.IsEnabled = txtM1MaxCurrent.IsEnabled =
                        txtM2ID.IsEnabled /*   */= txtM2MinDegree.IsEnabled =
                        txtM2MaxDegree.IsEnabled = txtM2MaxCurrent.IsEnabled = false;
                        break;
                }

            }
        }

        void init()
        {
            cmbPort.Items.Clear();
            for (PortNo = 1; PortNo <= 20; PortNo++) { cmbPort.Items.Add(PortName); }
            cmbPort.SelectedIndex = 7;
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            switch (((Button)sender).Name)
            {
                case "btnExit":
                    MessageBoxResult res = MessageBox.Show("Are you sure to EXIT ?", "Sure?", MessageBoxButton.YesNo, MessageBoxImage.Question, MessageBoxResult.No);
                    if (res == MessageBoxResult.Yes)
                    {
                        flgExit = true;
                        Application.Current.Shutdown();
                        //for (int i = 0; i < Application.Current.Windows.Count-1; i++)
                        //{
                        //    Application.Current.Windows[i].Close();
                        //}
                    }
                    break;
                case "btnConnect":
                    {
                        int baudrate = Baudrate[cmbBaudrate.SelectedIndex];

                        if (serialPort == null)
                        {
                            serialPort = new SerialPort()
                            {
                                BaudRate = baudrate,
                                DataBits = 8,
                                StopBits = StopBits.One,
                                Parity = Parity.None,
                                PortName = cmbPort.SelectedValue.ToString(),
                                ReadTimeout = 3000,
                                WriteTimeout = 3000
                            };
                        }
                        try
                        {
                            if (!serialPort.IsOpen)
                            {
                                serialPort.Open();
                                btnConnect.Content = "Connected";
                                btnConnect.Background = new SolidColorBrush(Color.FromRgb(10, 255, 10));
                                tmrScanPort.Start();
                                tmrUpdateForm.Start();
                                lblPortError.Content = "Port is Opened";
                            }
                            else
                            {
                                serialPort.Close();
                                serialPort = null;
                                btnConnect.Content = "Disconnected";
                                btnConnect.Background = new SolidColorBrush(Color.FromRgb(255, 10, 10));
                                tmrScanPort.Stop();
                                tmrUpdateForm.Stop();
                                lblPortError.Content = "Port is Closed";
                            }
                        }
                        catch (Exception ee)
                        {
                            serialPort = null;
                            lblPortError.Content = ee.Message.ToString();
                            tmrScanPort.Stop();
                            tmrUpdateForm.Stop();
                        }
                    }
                    break;
                case "btnSupplyOnOff":
                    {
                        if (serialPort == null || !serialPort.IsOpen) { return; }

                        if (!byte.TryParse(txtM1ID.Text.ToString(), out byte M1ID)) { M1ID = 1; }
                        if (!byte.TryParse(txtM1MinDegree.Text.ToString(), out byte M1MinDegree)) { M1MinDegree = 0; }
                        if (!byte.TryParse(txtM1MaxDegree.Text.ToString(), out byte M1MaxDegree)) { M1MaxDegree = 180; }
                        if (!byte.TryParse(txtM1MaxCurrent.Text.ToString(), out byte M1MaxCurrent)) { M1MaxCurrent = 1; }

                        if (!byte.TryParse(txtM2ID.Text.ToString(), out byte M2ID)) { M2ID = 2; }
                        if (!byte.TryParse(txtM2MinDegree.Text.ToString(), out byte M2MinDegree)) { M2MinDegree = 0; }
                        if (!byte.TryParse(txtM2MaxDegree.Text.ToString(), out byte M2MaxDegree)) { M2MaxDegree = 180; }
                        if (!byte.TryParse(txtM2MaxCurrent.Text.ToString(), out byte M2MaxCurrent)) { M2MaxCurrent = 1; }

                        //if (Telemetries.ServoAdjusterBoard.MOTORS_SUPPLY_STATUS)
                        if (btnSupplyOnOff.Content.Equals("Turned OFF Supply"))
                        {
                            txtM1ID.IsEnabled =
                            txtM1MinDegree.IsEnabled =
                            txtM1MaxDegree.IsEnabled =
                            txtM1MaxCurrent.IsEnabled =
                            txtM2ID.IsEnabled =
                            txtM2MinDegree.IsEnabled =
                            txtM2MaxDegree.IsEnabled =
                            txtM2MaxCurrent.IsEnabled = false;

                            btnSupplyOnOff.Content = "Turned ON Supply";
                            btnSupplyOnOff.Background = new SolidColorBrush(Color.FromRgb(10, 255, 10));
                            
                            //Turn ON command
                            byte[] cmd = new byte[]
                            {
                            0xAF, 0xBF, 0x00, Board.TURN_ON_SUPPLY,
                            M1ID, M1MinDegree, M1MaxDegree, M1MaxCurrent,
                            M2ID, M2MinDegree, M2MaxDegree, M2MaxCurrent,
                            0x00, 0x00,
                            0xFB, 0xFA
                            };
                            cmd[02] = (byte)(cmd.Length);
                            //cmd[cmd.Length - 3] = (byte)CHK;
                            //cmd[cmd.Length - 2] = (byte)CHK;
                            serialPort.Write(cmd, 0, cmd.Length);
                        }
                        else if (btnSupplyOnOff.Content.Equals("Turned ON Supply"))
                        {
                            txtM1ID.IsEnabled =
                            txtM1MinDegree.IsEnabled =
                            txtM1MaxDegree.IsEnabled =
                            txtM1MaxCurrent.IsEnabled =
                            txtM2ID.IsEnabled =
                            txtM2MinDegree.IsEnabled =
                            txtM2MaxDegree.IsEnabled =
                            txtM2MaxCurrent.IsEnabled = true;

                            btnSupplyOnOff.Content = "Turned OFF Supply";
                            btnSupplyOnOff.Background = new SolidColorBrush(Color.FromRgb(255, 10, 10));

                            //Turn OFF command
                            byte[] cmd = new byte[]
                            {
                            0xAF, 0xBF, 0x00, Board.TURN_OFF_SUPPLY,
                            M1ID, M1MinDegree, M1MaxDegree, M1MaxCurrent,
                            M2ID, M2MinDegree, M2MaxDegree, M2MaxCurrent,
                            0x00, 0x00,
                            0xFB, 0xFA
                            };
                            cmd[02] = (byte)(cmd.Length);
                            //cmd[cmd.Length - 3] = (byte)CHK;
                            //cmd[cmd.Length - 2] = (byte)CHK;
                            serialPort.Write(cmd, 0, cmd.Length);
                        }
                        Telemetries.ServoAdjusterBoard.MOTORS_SUPPLY_STATUS_UpdateTime = 0;
                    }
                    break;
                case "btnMotor1Start":
                    {
                        //if (Telemetries.ServoAdjusterBoard.MOTOR01_START_STATUS)
                        if (btnMotor1Start.Content.Equals("STOPED"))
                        {
                            //START Motor 1 command
                            byte[] cmd = new byte[]
                            {
                            0xAF, 0xBF, 0x00,
                            (rbtnMotor1OneTime.IsChecked == true) ? Board.MOTOR01_START_ONE_TIME :
                            (rbtnMotor1Continue.IsChecked == true) ? Board.MOTOR01_START_CONTINUES : Board.MOTOR01_STOP,
                            FromToNumbers[cmbMotor1From.SelectedIndex],
                            FromToNumbers[cmbMotor1To.SelectedIndex],
                            0x00, 0x00,
                            0xFB, 0xFA
                            };
                            cmd[02] = (byte)(cmd.Length);
                            //cmd[cmd.Length - 3] = (byte)CHK;
                            //cmd[cmd.Length - 2] = (byte)CHK;
                            serialPort.Write(cmd, 0, cmd.Length);
                            btnMotor1Start.Content = "STARTED";
                            btnMotor1Start.Background = new SolidColorBrush(Color.FromRgb(10, 255, 10));
                        }
                        else if (btnMotor1Start.Content.Equals("STARTED"))
                        {
                            //STOP Motor 1 command
                            byte[] cmd = new byte[]
                            {
                            0xAF, 0xBF, 0x00,
                            Board.MOTOR01_STOP,
                            FromToNumbers[cmbMotor1From.SelectedIndex],
                            FromToNumbers[cmbMotor1To.SelectedIndex],
                            0x00, 0x00,
                            0xFB, 0xFA
                            };
                            cmd[02] = (byte)(cmd.Length);
                            //cmd[cmd.Length - 3] = (byte)CHK;
                            //cmd[cmd.Length - 2] = (byte)CHK;
                            serialPort.Write(cmd, 0, cmd.Length);
                            btnMotor1Start.Content = "STOPED";
                            btnMotor1Start.Background = new SolidColorBrush(Color.FromRgb(255, 10, 10));
                        }
                        Telemetries.ServoAdjusterBoard.MOTOR01_START_STATUS_UpdateTime = 0;
                    }
                    break;
                case "btnMotor2Start":
                    {
                        //if (Telemetries.ServoAdjusterBoard.MOTOR02_START_STATUS)
                        if (btnMotor2Start.Content.Equals("STOPED"))
                        {
                            //START Motor 2 command
                            byte[] cmd = new byte[]
                            {
                            0xAF, 0xBF, 0x00,
                            (rbtnMotor2OneTime.IsChecked == true) ? Board.MOTOR02_START_ONE_TIME :
                            (rbtnMotor2Continue.IsChecked == true) ? Board.MOTOR02_START_CONTINUES : Board.MOTOR02_START_ONE_TIME,
                            FromToNumbers[cmbMotor2From.SelectedIndex],
                            FromToNumbers[cmbMotor2To.SelectedIndex],
                            0x00, 0x00,
                            0xFB, 0xFA
                            };
                            cmd[02] = (byte)(cmd.Length);
                            //cmd[cmd.Length - 3] = (byte)CHK;
                            //cmd[cmd.Length - 2] = (byte)CHK;
                            serialPort.Write(cmd, 0, cmd.Length);
                            btnMotor2Start.Content = "STARTED";
                            btnMotor2Start.Background = new SolidColorBrush(Color.FromRgb(10, 255, 10));
                        }
                        else if (btnMotor2Start.Content.Equals("STARTED"))
                        {
                            //STOP Motor 2 command
                            byte[] cmd = new byte[]
                            {
                            0xAF, 0xBF, 0x00,
                            Board.MOTOR02_STOP,
                            FromToNumbers[cmbMotor2From.SelectedIndex],
                            FromToNumbers[cmbMotor2To.SelectedIndex],
                            0x00, 0x00,
                            0xFB, 0xFA
                            };
                            cmd[02] = (byte)(cmd.Length);
                            //cmd[cmd.Length - 3] = (byte)CHK;
                            //cmd[cmd.Length - 2] = (byte)CHK;
                            serialPort.Write(cmd, 0, cmd.Length);
                            btnMotor2Start.Content = "STOPED";
                            btnMotor2Start.Background = new SolidColorBrush(Color.FromRgb(255, 10, 10));
                        }
                        Telemetries.ServoAdjusterBoard.MOTOR02_START_STATUS_UpdateTime = 0;
                    }
                    break;
            }
        }

        private void ComboBox_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {

        }

    }

    class AngleUpdate
    {
        private double score;

        public double Score
        {
            get { return score; }
            set
            {
                score = value;
                if (PropertyChanged != null)
                {
                    PropertyChanged(this, new PropertyChangedEventArgs("Score"));
                }
            }
        }


        public AngleUpdate(double scr)
        {
            this.Score = scr;
        }


        #region INotifyPropertyChanged Members

        public event PropertyChangedEventHandler PropertyChanged;

        #endregion
    }
}
