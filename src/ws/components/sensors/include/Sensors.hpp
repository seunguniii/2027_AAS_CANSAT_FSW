#pragma once

#include <cstdint>
#include <cstddef>
#include "States.hpp"
#include "I2C.hpp"

namespace Sensor{
  struct __attribute__((__packed__)) SensorHeader{
    uint32_t timestamp; //[ms]		system/mission time since boot	4bytes
    State::Health health;	//		sensor health/reliability	1byte
  };

  struct __attribute__((__packed__)) IMU{
    SensorHeader header;//		sensor header			5bytes
    float accel[3];	//[m/s^2]	acceleration	right back down	12bytes
    float rot_rate[3];	//[deg/s] 	rotation rates	roll pitch yaw	12bytes
    float q[4];		//		quaternion	x y z w		16bytes
  }; 			//		struct imu			45bytes
  
  struct __attribute__((__packed__)) Barometer{
    SensorHeader header;//		sensor header			5bytes
    float altitude;	//[m]		altitude, 0.1m res		4bytes
    float pressure;	//[pa]		air pressure, 1pa res		4bytes
    float temperature; 	//[C*]		temperature, 0.1 *C res		4bytes
  };			//		struct barometer		17bytes
  
  struct __attribute__((__packed__)) PowerMonitor{
    SensorHeader header;//		sensor header			5bytes
    float voltage;	//[V]		0.1V res			4bytes
    float current;	//[mA]		1mA res				4bytes
    float shunt_voltage;//[V]		opt.				4bytes
    float power;	//[W]		opt.				4bytes
  };			//		struct power monitor		21bytes
  
  struct __attribute__((__packed__)) Magnetometer{
    SensorHeader header;//		sensor header			5bytes
    float mag[3];	//[mG]		east south down, 1mG res	12bytes
  };			//		struct magnetometer		17bytes

  
  struct __attribute__((__packed__)) GNSS{
    SensorHeader header;//		sensor header			5bytes
    uint32_t gnss_time;	//[default]	gnss provided time		4bytes
    float position[3];	//[deg deg m]	lat lon alt			12bytes
    uint8_t sats;	//		# of sats			1byte
  };			//		struct gnss			22bytes
  
  
}//namespace Sensor


namespace IMU{
  class BNO085{
    public:
      Sensor::IMU getData();
    private:
  };
}

namespace Barometer{
  class BMP581{
    public:
      bool init(I2C::Bus& bus, uint8_t address);
      bool calibrate(float P0, float T0, float H0);
      Sensor::Barometer getData();
    
    private:
      i2c_master_dev_handle_t device_handle = nullptr;
      
      static constexpr uint8_t REG_CHIP_ID = 0x01;
      static constexpr uint8_t REG_INT_STATUS = 0x27;    
      static constexpr uint8_t REG_TEMP_DATA = 0x1D;
      static constexpr uint8_t REG_OSR_CONFIG = 0x36;
      static constexpr uint8_t REG_ODR_CONFIG = 0x37;
      
      //ODR 20Hz  = 0x15 //ref. Bosch ODR table
      //pwr_mode  = 0x01 //NORMAL
      //0x15 << 2 = 0x54
      static constexpr uint8_t ODR_CONFIG_20HZ_NORMAL = 0x55;
      
      //enable pressure reading
      //pressure enabled = 0x40
      //OSR_P            = 0x20
      //OSR_T            = 0x04
      //------------------------
      static constexpr uint8_t OSR_CONFIG = 0x64;
      
      static constexpr uint32_t I2C_FREQ_HZ = 100000;
      
      static constexpr float Rd = 287.05; //[J/(kg K)] gas const. for dry air
      static constexpr float g = 9.80665; //[m/s2] gravitational acceleration
      static constexpr float Kelvin = 273.15; //celcius to kelvin
      
      float PRESSURE0 = 101325; //[Pa] default air pressure @ sea level
                                 //set altitude with this pressure to ALTITUDE0
      float TEMPERATURE0 = 298.15; //[K] default temperature, 25 *C
                                   //set reference temperature for ALTITUDE0
      float ALTITUDE0 = 0; //[m] default altitude, 0m
                           //reference altitude for PRESSURE0 and TEMPERATURE0
      bool CALIBRATED = false;
      
      bool readRegisters(uint8_t reg, uint8_t* data, size_t length);
      bool writeRegisters(uint8_t reg, const uint8_t* data, size_t lenght);
      float calculateAltitude(float P, float T);
  };
}

namespace PowerMonitor{  
  class INA228{
    public:
      bool init(I2C::Bus& bus, uint8_t addresss);
      Sensor::PowerMonitor getData();
    private:
      i2c_master_dev_handle_t device_handle = nullptr;
      
      static constexpr uint8_t DEFAULT_ADDRESS = 0x40;

      //config regs
      static constexpr uint8_t REG_CONFIG       = 0x00;
      static constexpr uint8_t REG_ADC_CONFIG   = 0x01;
      static constexpr uint8_t REG_SHUNT_CAL    = 0x02;

      //measurement regs
      static constexpr uint8_t REG_VSHUNT       = 0x04;
      static constexpr uint8_t REG_VBUS         = 0x05;
      static constexpr uint8_t REG_DIETEMP      = 0x06;
      static constexpr uint8_t REG_CURRENT      = 0x07;
      static constexpr uint8_t REG_POWER        = 0x08;

      //id regs
      static constexpr uint8_t REG_MANUFACTURER = 0x3E;
      static constexpr uint8_t REG_DEVICE_ID    = 0x3F;

      static constexpr uint16_t EXPECTED_MANUFACTURER_ID = 0x5449;
      static constexpr uint16_t EXPECTED_DEVICE_ID      = 0x2281;

      //shunt
      static constexpr float SHUNT_RESISTANCE = 0.015f; // 15 mOhm
      
      static constexpr float MAX_EXPECTED_CURRENT_A = 0.2f;
      static constexpr float SHUNT_RESISTANCE_OHM = 0.015f;
      
      //ADC_CONFIG = 0xFB68
      //MODE   = 0xF cont bus, shunt, temp
      //VBUSCT = 0x5 1052us
      //VSHCT  = 0x5 1052us
      //VTCT   = 0x5 1052us
      //AVG    = 0x0 1sample
      //--------------------------
      static constexpr uint16_t ADC_CONFIG_VALUE = 0xFB68;
      
      static constexpr uint32_t I2C_FREQ_HZ = 100000;
      float current_lsb_A = 0.0f;

      bool read16(uint8_t reg, uint16_t& value);
      bool write16(uint8_t reg, uint16_t value);
      bool readRegisters(uint8_t reg, uint8_t* data, size_t length);
      bool writeRegisters(uint8_t reg, const uint8_t* data, size_t lenght);
  };
}

namespace Magnetometer{
  class MagSens{
    public:
      Sensor::Magnetometer getData();
    private:
  };
}

namespace GNSS{
  class Gnss{
    public:
      Sensor::GNSS getData();
    private:
  };
}
