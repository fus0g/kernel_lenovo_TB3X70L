//s_add new sensor driver here
//export funtions
/*TB3-X70L sensors (stock order: imx219, ov8856, hi545)*/
UINT32 IMX219_MIPI_RAW_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);
UINT32 HI545_MIPI_RAW_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);

/*OV*/
UINT32 OV5693_MIPI_RAW_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);
UINT32 OV5693_MIPI_RAW_QTECH_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);

/*S5K*/
UINT32 S5K3M2_MIPI_RAW_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);
UINT32 S5K3M2V2_MIPI_RAW_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);   // add s5k3m2 pdaf2.0
UINT32 S5K3M2SUNNY_MIPI_RAW_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc);



//! Add Sensor Init function here
//! Note:
//! 1. Add by the resolution from ""large to small"", due to large sensor
//!    will be possible to be main sensor.
//!    This can avoid I2C error during searching sensor.
//! 2. This file should be the same as mediatek\custom\common\hal\imgsensor\src\sensorlist.cpp
ACDK_KD_SENSOR_INIT_FUNCTION_STRUCT kdSensorList[MAX_NUM_OF_SUPPORT_SENSOR+1] =
{
	/* TB3-X70L: same slots as the stock kernel table: 0=imx219 (main), 1=ov8856 (not fitted, no driver), 2=hi545 (front) */
#if defined(IMX219_MIPI_RAW)
    {IMX219_SENSOR_ID, SENSOR_DRVNAME_IMX219_MIPI_RAW, IMX219_MIPI_RAW_SensorInit},
#endif
#if defined(IMX219_MIPI_RAW) || defined(HI545_MIPI_RAW)
    {0, {0}, NULL}, /* slot 1: ov8856 */
#endif
#if defined(HI545_MIPI_RAW)
    {HI545MIPI_SENSOR_ID, SENSOR_DRVNAME_HI545_MIPI_RAW, HI545_MIPI_RAW_SensorInit},
#endif
	/*S5K*/
#if defined(S5K3M2_MIPI_RAW)
    {S5K3M2_SENSOR_ID, SENSOR_DRVNAME_S5K3M2_MIPI_RAW, S5K3M2_MIPI_RAW_SensorInit},
#endif
#if defined(S5K3M2_MIPI_RAW_V2)
    {S5K3M2_V2_SENSOR_ID, SENSOR_DRVNAME_S5K3M2_MIPI_RAW_V2, S5K3M2V2_MIPI_RAW_SensorInit},  // add s5k3m2 pdaf2.0
#endif
#if defined(S5K3M2_MIPI_RAW_SUNNY)
    {S5K3M2_SUNNY_SENSOR_ID, SENSOR_DRVNAME_S5K3M2_MIPI_RAW_SUNNY, S5K3M2SUNNY_MIPI_RAW_SensorInit},
#endif
/*OV (OmniVision)*/
#if defined(OV5693_MIPI_RAW)
    {OV5693_SENSOR_ID, SENSOR_DRVNAME_OV5693_MIPI_RAW, OV5693_MIPI_RAW_SensorInit},
#endif
#if defined(OV5693_MIPI_RAW_QTECH)
    {OV5693_SENSOR_ID_QTECH, SENSOR_DRVNAME_OV5693_MIPI_RAW_QTECH, OV5693_MIPI_RAW_QTECH_SensorInit},
#endif


/*  ADD sensor driver before this line */
    {0,{0},NULL}, //end of list
};
//e_add new sensor driver here

