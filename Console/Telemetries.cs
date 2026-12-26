using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Threading.Tasks;

namespace ServoAdjusterLogger
{
    public class Telemetries
    {
        public static Board ServoAdjusterBoard { set; get; }
        public static BindingList<string> Logs = new BindingList<string>();
        public Telemetries() { ServoAdjusterBoard = new Board(); }
        
        static byte[] buffer = new byte[1024];
        static int widx = 0;
        static int ridx = 0;
        public static void ScanPort()
        {
            StringBuilder  log = new StringBuilder();
            int idx = 0;
            if (MainWindow.serialPort == null || !MainWindow.serialPort.IsOpen) { return; }

            
            ridx = MainWindow.serialPort.BytesToRead;
            if (ridx < 8) { return; }
            if (ridx + widx > buffer.Length - 1)
            { buffer = new byte[1024]; widx = 0; }
            if (ridx > buffer.Length - 1)
            { ridx = buffer.Length - 1; }

            MainWindow.serialPort.Read(buffer, widx, ridx);
            

            for (idx = widx; idx + 8 /* minimum size of a packet is 8 */ < buffer.Length - 1; idx++)
            {
                if (buffer[idx] == 0xAF && idx + buffer[idx + 2] < buffer.Length - 1 && buffer[idx + 1] == 0xBF &&
                    buffer[idx + buffer[idx + 2] - 2] == 0xFB && buffer[idx + buffer[idx + 2] - 1] == 0xFA) //Packet Prembles << buffer[idx + 2] contains size >>
                {
                    buffer[idx + 0] = buffer[idx + 1] = 0; //Clear conditions

                    switch (buffer[idx + 3])
                    {
                        case Board.TURN_ON_SUPPLY:
                        case Board.TURN_OFF_SUPPLY:
                            ServoAdjusterBoard.MOTORS_SUPPLY_STATUS = buffer[idx + 3] == Board.TURN_ON_SUPPLY;

                            ServoAdjusterBoard.Motor01.ID = buffer[idx + 4];
                            ServoAdjusterBoard.Motor01.MIN_DEGREE = buffer[idx + 5];
                            ServoAdjusterBoard.Motor01.MAX_DEGREE = buffer[idx + 6];
                            ServoAdjusterBoard.Motor01.MAX_CURRENT = buffer[idx + 7];

                            ServoAdjusterBoard.Motor02.ID = buffer[idx + 8];
                            ServoAdjusterBoard.Motor02.MIN_DEGREE = buffer[idx + 9];
                            ServoAdjusterBoard.Motor02.MAX_DEGREE = buffer[idx + 10];
                            ServoAdjusterBoard.Motor02.MAX_CURRENT = buffer[idx + 11];

                            ServoAdjusterBoard.MOTORS_SUPPLY_STATUS_UpdateTime = DateTime.UtcNow.Ticks;
                            log.Clear();
                            log.Append(string.Format("{0}, ", buffer[idx + 3] == Board.TURN_ON_SUPPLY ? "TURN_ON_SUPPLY " : "TURN_OFF_SUPPLY"));
                            log.Append(string.Format("{0:00}, ", ServoAdjusterBoard.Motor01.ID));
                            log.Append(string.Format("{0:000}, ", ServoAdjusterBoard.Motor01.MIN_DEGREE));
                            log.Append(string.Format("{0:000}, ", ServoAdjusterBoard.Motor01.MAX_DEGREE));
                            log.Append(string.Format("{0:00} A, ", ServoAdjusterBoard.Motor01.MAX_CURRENT));
                            log.Append(string.Format("{0:00}, ", ServoAdjusterBoard.Motor02.ID));
                            log.Append(string.Format("{0:000}, ", ServoAdjusterBoard.Motor02.MIN_DEGREE));
                            log.Append(string.Format("{0:000}, ", ServoAdjusterBoard.Motor02.MAX_DEGREE));
                            log.Append(string.Format("{0:00} A", ServoAdjusterBoard.Motor02.MAX_CURRENT));

                            Logger.Save("Request", "Supply",log, "Datetime, Command, Motor 01 ID, Min Degree, Max Degree, Max Current," +
                                                                            " Motor 02 ID, Min Degree, Max Degree, Max Current");
                            break;
                        case Board.MOTOR01_START_ONE_TIME:
                        case Board.MOTOR01_START_CONTINUES:
                        case Board.MOTOR01_STOP:
                            ServoAdjusterBoard.MOTOR01_START_STATUS = buffer[idx + 3] != Board.MOTOR01_STOP;
                            ServoAdjusterBoard.MOTOR01_START_CONTINUES_STATUS = buffer[idx + 3] == Board.MOTOR01_START_CONTINUES;
                            ServoAdjusterBoard.MOTOR01_START_FROM = buffer[idx + 4];
                            ServoAdjusterBoard.MOTOR01_START_TO = buffer[idx + 5];

                            ServoAdjusterBoard.MOTOR01_START_STATUS_UpdateTime = DateTime.UtcNow.Ticks;
                            log.Clear();
                            log.Append(string.Format("{0}, ", buffer[idx + 3] == Board.MOTOR01_STOP ? "Motor 01 Stoped" :
                                buffer[idx + 3] == Board.MOTOR01_START_ONE_TIME ? "Motor 01 Started One Time" :
                                buffer[idx + 3] == Board.MOTOR01_START_CONTINUES ? "Motor 01 Started Continues" : "" ));
                            log.Append(string.Format("{0}, ", ServoAdjusterBoard.MOTOR01_START_FROM));
                            log.Append(string.Format("{0} ", ServoAdjusterBoard.MOTOR01_START_TO));

                            Logger.Save("Request", "Motor 01", log, "Datetime, Command, From, To");
                            break;
                        case Board.MOTOR02_START_ONE_TIME:
                        case Board.MOTOR02_START_CONTINUES:
                        case Board.MOTOR02_STOP:
                            ServoAdjusterBoard.MOTOR02_START_STATUS = buffer[idx + 3] != Board.MOTOR02_STOP;
                            ServoAdjusterBoard.MOTOR02_START_CONTINUES_STATUS = buffer[idx + 3] == Board.MOTOR02_START_CONTINUES;
                            ServoAdjusterBoard.MOTOR02_START_FROM = buffer[idx + 4];
                            ServoAdjusterBoard.MOTOR02_START_TO = buffer[idx + 5];

                            ServoAdjusterBoard.MOTOR02_START_STATUS_UpdateTime = DateTime.UtcNow.Ticks;
                            log.Clear();
                            log.Append(string.Format("{0}, ", buffer[idx + 3] == Board.MOTOR02_STOP ? "Motor 02 Stoped" :
                                buffer[idx + 3] == Board.MOTOR02_START_ONE_TIME ? "Motor 02 Started One Time" :
                                buffer[idx + 3] == Board.MOTOR02_START_CONTINUES ? "Motor 02 Started Continues" : ""));
                            log.Append(string.Format("{0}, ", ServoAdjusterBoard.MOTOR02_START_FROM));
                            log.Append(string.Format("{0} ", ServoAdjusterBoard.MOTOR02_START_TO));

                            Logger.Save("Request", "Motor 02", log, "Datetime, Command, From, To");
                            break;
                        case Board.TELE_VALUES:
                            ServoAdjusterBoard.MOTORS_VBAT_VALUE = (short)(buffer[idx + 0x04] | (buffer[idx + 0x5] << 8));
                            ServoAdjusterBoard.MOTORS_VOLTAGE_VALUE = (short)(buffer[idx + 0x06] | (buffer[idx + 0x07] << 8));
                            ServoAdjusterBoard.MOTORS_CURRENT_VALUE = (short)(buffer[idx + 0x08] | (buffer[idx + 0x09] << 8));

                            ServoAdjusterBoard.Motor01.NOW_DEGREE = buffer[idx + 0x0A];// (short)(buffer[idx + 0x0A] | (buffer[idx + 0x0B] << 8));
                            ServoAdjusterBoard.Motor01.GYROS_X_DEGREE = (short)(buffer[idx + 0x0C] | (buffer[idx + 0x0D] << 8)); // X AXIS
                            ServoAdjusterBoard.Motor01.GYROS_Y_DEGREE = (short)(buffer[idx + 0x0E] | (buffer[idx + 0x0F] << 8)); // Y AXIS
                            ServoAdjusterBoard.Motor01.GYROS_Z_DEGREE = (short)(buffer[idx + 0x10] | (buffer[idx + 0x11] << 8)); // X AXIS
                            ServoAdjusterBoard.Motor01.TEMPERATURE/**/= (short)(buffer[idx + 0x12] | (buffer[idx + 0x13] << 8)); // TEMP

                            ServoAdjusterBoard.Motor02.NOW_DEGREE = buffer[idx + 0x14];// (short)(buffer[idx + 0x14] | (buffer[idx + 0x15] << 8));
                            ServoAdjusterBoard.Motor02.GYROS_X_DEGREE = (short)(buffer[idx + 0x16] | (buffer[idx + 0x17] << 8)); // X AXIS
                            ServoAdjusterBoard.Motor02.GYROS_Y_DEGREE = (short)(buffer[idx + 0x18] | (buffer[idx + 0x19] << 8)); // Y AXIS
                            ServoAdjusterBoard.Motor02.GYROS_Z_DEGREE = (short)(buffer[idx + 0x1A] | (buffer[idx + 0x1B] << 8)); // Z AXIS
                            ServoAdjusterBoard.Motor02.TEMPERATURE/**/= (short)(buffer[idx + 0x1C] | (buffer[idx + 0x1D] << 8)); //TEMP

                            ServoAdjusterBoard.MOTORS_SUPPLY_STATUS = buffer[idx + 0x1E] == Board.TURN_ON_SUPPLY;

                            ServoAdjusterBoard.MOTOR01_START_STATUS = buffer[idx + 0x1F] != Board.MOTOR01_STOP;
                            ServoAdjusterBoard.MOTOR01_START_CONTINUES_STATUS = buffer[idx + 0x1F] == Board.MOTOR01_START_CONTINUES;

                            ServoAdjusterBoard.MOTOR02_START_STATUS = buffer[idx + 0x20] != Board.MOTOR02_STOP;
                            ServoAdjusterBoard.MOTOR02_START_CONTINUES_STATUS = buffer[idx + 0x20] == Board.MOTOR02_START_CONTINUES;

                            log.Clear();
                            log.Append("TELE_VALUES, ");
                            log.Append(string.Format("{0:00.000} V, ", (float)ServoAdjusterBoard.MOTORS_VBAT_VALUE / 1000));
                            log.Append(string.Format("{0:00.000} V, ", (float)ServoAdjusterBoard.MOTORS_VOLTAGE_VALUE / 1000));
                            log.Append(string.Format("{0:00.000} A, ", (float)ServoAdjusterBoard.MOTORS_CURRENT_VALUE / 1000));
                            log.Append(string.Format("{0}, ", buffer[idx + 0x1E] == Board.TURN_ON_SUPPLY ? "TURN_ON_SUPPLY " : "TURN_OFF_SUPPLY"));
                            log.Append(string.Format("{0}, ", buffer[idx + 0x1F] == Board.MOTOR01_STOP ? "Motor 01 Stoped" :
                                buffer[idx + 0x1F] == Board.MOTOR01_START_ONE_TIME ? "Motor 01 Started One Time" :
                                buffer[idx + 0x1F] == Board.MOTOR01_START_CONTINUES ? "Motor 01 Started Continues" : "Motor 01 Stoped"));
                            log.Append(string.Format("{0:000}, ", ServoAdjusterBoard.Motor01.NOW_DEGREE));
                            log.Append(string.Format("{0}, ", buffer[idx + 0x20] == Board.MOTOR02_STOP ? "Motor 02 Stoped" :
                                buffer[idx + 0x20] == Board.MOTOR02_START_ONE_TIME ? "Motor 02 Started One Time" :
                                buffer[idx + 0x20] == Board.MOTOR02_START_CONTINUES ? "Motor 02 Started Continues" : "Motor 02 Stoped"));
                            log.Append(string.Format("{0:000} ", ServoAdjusterBoard.Motor02.NOW_DEGREE));

                            Logger.Save("Response", "TELE VALUES", log, "Datetime, Command, Battery Voltage, Supply Voltage, Supply Current, " +
                                                                        "Supply Status, Motor 01 Status, Motor 01 Degree, Motor 02 Status, Motor 02 Degree");
                            StringBuilder strLog = new StringBuilder();
                            strLog.Append(string.Format("{0:HH:mm:ss.ff},    ", DateTime.Now));
                            strLog.Append(string.Format("BAT: {0:00.000} V,    ", (float)ServoAdjusterBoard.MOTORS_VBAT_VALUE / 1000));
                            strLog.Append(string.Format("SUPPLY: {0:00.000} V,    ", (float)ServoAdjusterBoard.MOTORS_VOLTAGE_VALUE / 1000));
                            strLog.Append(string.Format("{0:00.000} A,    ", (float)ServoAdjusterBoard.MOTORS_CURRENT_VALUE / 1000));
                            strLog.Append(string.Format("M1 {0:000} °,    ", ServoAdjusterBoard.Motor01.NOW_DEGREE));
                            strLog.Append(string.Format("M2 {0:000} °", ServoAdjusterBoard.Motor02.NOW_DEGREE));

                            lock (Logs) { Logs.Add(strLog.ToString()); if (Logs.Count > 1000) { Logs.RemoveAt(0); } }
                            break;
                    }
                    idx += buffer[idx + 2];
                }
            }
            ridx = idx;
            widx = ridx;
        }
    }
}
