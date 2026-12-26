using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ServoAdjusterLogger
{
    public class Motor
    {
        //////////////////////////////////////////////////////////
        public int ID { set; get; }
        public int MIN_DEGREE { set; get; }
        public int MAX_DEGREE { set; get; }
        public int MAX_CURRENT { set; get; }
        public int FROM_DEGREE { set; get; }
        public int TO_DEGREE { set; get; }
        public int NOW_DEGREE { set; get; }
        public int  GYROS_X_DEGREE { set; get; }
        public int  GYROS_Y_DEGREE { set; get; }
        public int  GYROS_Z_DEGREE { set; get; }
        public int  TEMPERATURE { set; get; }
        public bool DOIT_ONCE { set; get; }
        public bool START { set; get; }

        public Motor(int id)
        {
            long now = DateTime.Now.Ticks;

            this.ID = id;
            this.MIN_DEGREE = 0;
            this.MAX_DEGREE = 180;
            this.MAX_CURRENT = 2;
            this.FROM_DEGREE = 0;
            this.TO_DEGREE = 180;
            this.NOW_DEGREE = 0;
        }
    }
}
