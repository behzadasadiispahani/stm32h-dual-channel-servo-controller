using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ServoAdjusterLogger
{
    public class Board
    {
        public const byte TELE_VALUES = 0xE1;

        public const byte TURN_ON_SUPPLY = 0xF1;
        public const byte TURN_OFF_SUPPLY = 0xF2;
        
        public const byte MOTOR01_START_ONE_TIME = 0xF3;
        public const byte MOTOR01_START_CONTINUES = 0xF4;
        public const byte MOTOR01_STOP = 0xF5;

        public const byte MOTOR02_START_ONE_TIME = 0xF6;
        public const byte MOTOR02_START_CONTINUES = 0xF7;
        public const byte MOTOR02_STOP = 0xF8;


        public long MOTORS_SUPPLY_STATUS_UpdateTime { set; get; }
        public bool MOTORS_SUPPLY_STATUS { set; get; }

        public long MOTOR01_START_STATUS_UpdateTime { set; get; }
        public bool MOTOR01_START_STATUS { set; get; }
        public bool MOTOR01_START_CONTINUES_STATUS { set; get; }
        public byte MOTOR01_START_FROM { set; get; }
        public byte MOTOR01_START_TO { set; get; }

        public long MOTOR02_START_STATUS_UpdateTime { set; get; }
        public bool MOTOR02_START_STATUS { set; get; }
        public bool MOTOR02_START_CONTINUES_STATUS { set; get; }
        public byte MOTOR02_START_FROM { set; get; }
        public byte MOTOR02_START_TO { set; get; }

        public long MOTORS_TELE_VALUE_UpdateTime { set; get; }
        public short MOTORS_VBAT_VALUE { set; get; }
        public short MOTORS_CURRENT_VALUE { set; get; }
        public short MOTORS_VOLTAGE_VALUE { set; get; }

        public Motor Motor01 { set; get; }
        public Motor Motor02 { set; get; }

        public Board()
        {
            long now = DateTime.Now.Ticks;
            this.MOTORS_SUPPLY_STATUS = false;
            this.MOTORS_VBAT_VALUE = 0;
            this.MOTORS_CURRENT_VALUE = 0;
            this.MOTORS_VOLTAGE_VALUE = 0;
            this.MOTORS_SUPPLY_STATUS_UpdateTime = now;
            this.MOTORS_TELE_VALUE_UpdateTime = now;
            this.Motor01 = new Motor(01);
            this.Motor02 = new Motor(02);
        }
    }
}
