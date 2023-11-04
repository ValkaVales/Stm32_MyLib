#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_NT35510

void LcdAndTouch::init_Nt35510()
{
  HAL_Delay( 50 );

  readAndCheckDisplayID();

  MyFsmc::writeReg( 0xF000, 0x55 );
  MyFsmc::writeReg( 0xF001, 0xAA );
  MyFsmc::writeReg( 0xF002, 0x52 );
  MyFsmc::writeReg( 0xF003, 0x08 );
  MyFsmc::writeReg( 0xF004, 0x01 );
  MyFsmc::writeReg( 0xB000, 0x0D );
  MyFsmc::writeReg( 0xB001, 0x0D );
  MyFsmc::writeReg( 0xB002, 0x0D );
  MyFsmc::writeReg( 0xB600, 0x34 );
  MyFsmc::writeReg( 0xB601, 0x34 );
  MyFsmc::writeReg( 0xB602, 0x34 );
  MyFsmc::writeReg( 0xB100, 0x0D );
  MyFsmc::writeReg( 0xB101, 0x0D );
  MyFsmc::writeReg( 0xB102, 0x0D );
  MyFsmc::writeReg( 0xB700, 0x34 );
  MyFsmc::writeReg( 0xB701, 0x34 );
  MyFsmc::writeReg( 0xB702, 0x34 );
  MyFsmc::writeReg( 0xB200, 0x00 );
  MyFsmc::writeReg( 0xB201, 0x00 );
  MyFsmc::writeReg( 0xB202, 0x00 );
  MyFsmc::writeReg( 0xB800, 0x24 );
  MyFsmc::writeReg( 0xB801, 0x24 );
  MyFsmc::writeReg( 0xB802, 0x24 );
  MyFsmc::writeReg( 0xBF00, 0x01 );
  MyFsmc::writeReg( 0xB300, 0x0F );
  MyFsmc::writeReg( 0xB301, 0x0F );
  MyFsmc::writeReg( 0xB302, 0x0F );
  MyFsmc::writeReg( 0xB900, 0x34 );
  MyFsmc::writeReg( 0xB901, 0x34 );
  MyFsmc::writeReg( 0xB902, 0x34 );
  MyFsmc::writeReg( 0xB500, 0x08 );
  MyFsmc::writeReg( 0xB501, 0x08 );
  MyFsmc::writeReg( 0xB502, 0x08 );
  MyFsmc::writeReg( 0xC200, 0x03 );
  MyFsmc::writeReg( 0xBA00, 0x24 );
  MyFsmc::writeReg( 0xBA01, 0x24 );
  MyFsmc::writeReg( 0xBA02, 0x24 );
  MyFsmc::writeReg( 0xBC00, 0x00 );
  MyFsmc::writeReg( 0xBC01, 0x78 );
  MyFsmc::writeReg( 0xBC02, 0x00 );
  MyFsmc::writeReg( 0xBD00, 0x00 );
  MyFsmc::writeReg( 0xBD01, 0x78 );
  MyFsmc::writeReg( 0xBD02, 0x00 );
  MyFsmc::writeReg( 0xBE00, 0x00 );
  MyFsmc::writeReg( 0xBE01, 0x64 );
  MyFsmc::writeReg( 0xD100, 0x00 );
  MyFsmc::writeReg( 0xD101, 0x33 );
  MyFsmc::writeReg( 0xD102, 0x00 );
  MyFsmc::writeReg( 0xD103, 0x34 );
  MyFsmc::writeReg( 0xD104, 0x00 );
  MyFsmc::writeReg( 0xD105, 0x3A );
  MyFsmc::writeReg( 0xD106, 0x00 );
  MyFsmc::writeReg( 0xD107, 0x4A );
  MyFsmc::writeReg( 0xD108, 0x00 );
  MyFsmc::writeReg( 0xD109, 0x5C );
  MyFsmc::writeReg( 0xD10A, 0x00 );
  MyFsmc::writeReg( 0xD10B, 0x81 );
  MyFsmc::writeReg( 0xD10C, 0x00 );
  MyFsmc::writeReg( 0xD10D, 0xA6 );
  MyFsmc::writeReg( 0xD10E, 0x00 );
  MyFsmc::writeReg( 0xD10F, 0xE5 );
  MyFsmc::writeReg( 0xD110, 0x01 );
  MyFsmc::writeReg( 0xD111, 0x13 );
  MyFsmc::writeReg( 0xD112, 0x01 );
  MyFsmc::writeReg( 0xD113, 0x54 );
  MyFsmc::writeReg( 0xD114, 0x01 );
  MyFsmc::writeReg( 0xD115, 0x82 );
  MyFsmc::writeReg( 0xD116, 0x01 );
  MyFsmc::writeReg( 0xD117, 0xCA );
  MyFsmc::writeReg( 0xD118, 0x02 );
  MyFsmc::writeReg( 0xD119, 0x00 );
  MyFsmc::writeReg( 0xD11A, 0x02 );
  MyFsmc::writeReg( 0xD11B, 0x01 );
  MyFsmc::writeReg( 0xD11C, 0x02 );
  MyFsmc::writeReg( 0xD11D, 0x34 );
  MyFsmc::writeReg( 0xD11E, 0x02 );
  MyFsmc::writeReg( 0xD11F, 0x67 );
  MyFsmc::writeReg( 0xD120, 0x02 );
  MyFsmc::writeReg( 0xD121, 0x84 );
  MyFsmc::writeReg( 0xD122, 0x02 );
  MyFsmc::writeReg( 0xD123, 0xA4 );
  MyFsmc::writeReg( 0xD124, 0x02 );
  MyFsmc::writeReg( 0xD125, 0xB7 );
  MyFsmc::writeReg( 0xD126, 0x02 );
  MyFsmc::writeReg( 0xD127, 0xCF );
  MyFsmc::writeReg( 0xD128, 0x02 );
  MyFsmc::writeReg( 0xD129, 0xDE );
  MyFsmc::writeReg( 0xD12A, 0x02 );
  MyFsmc::writeReg( 0xD12B, 0xF2 );
  MyFsmc::writeReg( 0xD12C, 0x02 );
  MyFsmc::writeReg( 0xD12D, 0xFE );
  MyFsmc::writeReg( 0xD12E, 0x03 );
  MyFsmc::writeReg( 0xD12F, 0x10 );
  MyFsmc::writeReg( 0xD130, 0x03 );
  MyFsmc::writeReg( 0xD131, 0x33 );
  MyFsmc::writeReg( 0xD132, 0x03 );
  MyFsmc::writeReg( 0xD133, 0x6D );
  MyFsmc::writeReg( 0xD200, 0x00 );
  MyFsmc::writeReg( 0xD201, 0x33 );
  MyFsmc::writeReg( 0xD202, 0x00 );
  MyFsmc::writeReg( 0xD203, 0x34 );
  MyFsmc::writeReg( 0xD204, 0x00 );
  MyFsmc::writeReg( 0xD205, 0x3A );
  MyFsmc::writeReg( 0xD206, 0x00 );
  MyFsmc::writeReg( 0xD207, 0x4A );
  MyFsmc::writeReg( 0xD208, 0x00 );
  MyFsmc::writeReg( 0xD209, 0x5C );
  MyFsmc::writeReg( 0xD20A, 0x00 );

  MyFsmc::writeReg( 0xD20B, 0x81 );
  MyFsmc::writeReg( 0xD20C, 0x00 );
  MyFsmc::writeReg( 0xD20D, 0xA6 );
  MyFsmc::writeReg( 0xD20E, 0x00 );
  MyFsmc::writeReg( 0xD20F, 0xE5 );
  MyFsmc::writeReg( 0xD210, 0x01 );
  MyFsmc::writeReg( 0xD211, 0x13 );
  MyFsmc::writeReg( 0xD212, 0x01 );
  MyFsmc::writeReg( 0xD213, 0x54 );
  MyFsmc::writeReg( 0xD214, 0x01 );
  MyFsmc::writeReg( 0xD215, 0x82 );
  MyFsmc::writeReg( 0xD216, 0x01 );
  MyFsmc::writeReg( 0xD217, 0xCA );
  MyFsmc::writeReg( 0xD218, 0x02 );
  MyFsmc::writeReg( 0xD219, 0x00 );
  MyFsmc::writeReg( 0xD21A, 0x02 );
  MyFsmc::writeReg( 0xD21B, 0x01 );
  MyFsmc::writeReg( 0xD21C, 0x02 );
  MyFsmc::writeReg( 0xD21D, 0x34 );
  MyFsmc::writeReg( 0xD21E, 0x02 );
  MyFsmc::writeReg( 0xD21F, 0x67 );
  MyFsmc::writeReg( 0xD220, 0x02 );
  MyFsmc::writeReg( 0xD221, 0x84 );
  MyFsmc::writeReg( 0xD222, 0x02 );
  MyFsmc::writeReg( 0xD223, 0xA4 );
  MyFsmc::writeReg( 0xD224, 0x02 );
  MyFsmc::writeReg( 0xD225, 0xB7 );
  MyFsmc::writeReg( 0xD226, 0x02 );
  MyFsmc::writeReg( 0xD227, 0xCF );
  MyFsmc::writeReg( 0xD228, 0x02 );
  MyFsmc::writeReg( 0xD229, 0xDE );
  MyFsmc::writeReg( 0xD22A, 0x02 );
  MyFsmc::writeReg( 0xD22B, 0xF2 );
  MyFsmc::writeReg( 0xD22C, 0x02 );
  MyFsmc::writeReg( 0xD22D, 0xFE );
  MyFsmc::writeReg( 0xD22E, 0x03 );
  MyFsmc::writeReg( 0xD22F, 0x10 );
  MyFsmc::writeReg( 0xD230, 0x03 );
  MyFsmc::writeReg( 0xD231, 0x33 );
  MyFsmc::writeReg( 0xD232, 0x03 );
  MyFsmc::writeReg( 0xD233, 0x6D );
  MyFsmc::writeReg( 0xD300, 0x00 );
  MyFsmc::writeReg( 0xD301, 0x33 );
  MyFsmc::writeReg( 0xD302, 0x00 );
  MyFsmc::writeReg( 0xD303, 0x34 );
  MyFsmc::writeReg( 0xD304, 0x00 );
  MyFsmc::writeReg( 0xD305, 0x3A );
  MyFsmc::writeReg( 0xD306, 0x00 );
  MyFsmc::writeReg( 0xD307, 0x4A );
  MyFsmc::writeReg( 0xD308, 0x00 );
  MyFsmc::writeReg( 0xD309, 0x5C );
  MyFsmc::writeReg( 0xD30A, 0x00 );

  MyFsmc::writeReg( 0xD30B, 0x81 );
  MyFsmc::writeReg( 0xD30C, 0x00 );
  MyFsmc::writeReg( 0xD30D, 0xA6 );
  MyFsmc::writeReg( 0xD30E, 0x00 );
  MyFsmc::writeReg( 0xD30F, 0xE5 );
  MyFsmc::writeReg( 0xD310, 0x01 );
  MyFsmc::writeReg( 0xD311, 0x13 );
  MyFsmc::writeReg( 0xD312, 0x01 );
  MyFsmc::writeReg( 0xD313, 0x54 );
  MyFsmc::writeReg( 0xD314, 0x01 );
  MyFsmc::writeReg( 0xD315, 0x82 );
  MyFsmc::writeReg( 0xD316, 0x01 );
  MyFsmc::writeReg( 0xD317, 0xCA );
  MyFsmc::writeReg( 0xD318, 0x02 );
  MyFsmc::writeReg( 0xD319, 0x00 );
  MyFsmc::writeReg( 0xD31A, 0x02 );
  MyFsmc::writeReg( 0xD31B, 0x01 );
  MyFsmc::writeReg( 0xD31C, 0x02 );
  MyFsmc::writeReg( 0xD31D, 0x34 );
  MyFsmc::writeReg( 0xD31E, 0x02 );
  MyFsmc::writeReg( 0xD31F, 0x67 );
  MyFsmc::writeReg( 0xD320, 0x02 );
  MyFsmc::writeReg( 0xD321, 0x84 );
  MyFsmc::writeReg( 0xD322, 0x02 );
  MyFsmc::writeReg( 0xD323, 0xA4 );
  MyFsmc::writeReg( 0xD324, 0x02 );
  MyFsmc::writeReg( 0xD325, 0xB7 );
  MyFsmc::writeReg( 0xD326, 0x02 );
  MyFsmc::writeReg( 0xD327, 0xCF );
  MyFsmc::writeReg( 0xD328, 0x02 );
  MyFsmc::writeReg( 0xD329, 0xDE );
  MyFsmc::writeReg( 0xD32A, 0x02 );
  MyFsmc::writeReg( 0xD32B, 0xF2 );
  MyFsmc::writeReg( 0xD32C, 0x02 );
  MyFsmc::writeReg( 0xD32D, 0xFE );
  MyFsmc::writeReg( 0xD32E, 0x03 );
  MyFsmc::writeReg( 0xD32F, 0x10 );
  MyFsmc::writeReg( 0xD330, 0x03 );
  MyFsmc::writeReg( 0xD331, 0x33 );
  MyFsmc::writeReg( 0xD332, 0x03 );
  MyFsmc::writeReg( 0xD333, 0x6D );
  MyFsmc::writeReg( 0xD400, 0x00 );
  MyFsmc::writeReg( 0xD401, 0x33 );
  MyFsmc::writeReg( 0xD402, 0x00 );
  MyFsmc::writeReg( 0xD403, 0x34 );
  MyFsmc::writeReg( 0xD404, 0x00 );
  MyFsmc::writeReg( 0xD405, 0x3A );
  MyFsmc::writeReg( 0xD406, 0x00 );
  MyFsmc::writeReg( 0xD407, 0x4A );
  MyFsmc::writeReg( 0xD408, 0x00 );
  MyFsmc::writeReg( 0xD409, 0x5C );
  MyFsmc::writeReg( 0xD40A, 0x00 );
  MyFsmc::writeReg( 0xD40B, 0x81 );

  MyFsmc::writeReg( 0xD40C, 0x00 );
  MyFsmc::writeReg( 0xD40D, 0xA6 );
  MyFsmc::writeReg( 0xD40E, 0x00 );
  MyFsmc::writeReg( 0xD40F, 0xE5 );
  MyFsmc::writeReg( 0xD410, 0x01 );
  MyFsmc::writeReg( 0xD411, 0x13 );
  MyFsmc::writeReg( 0xD412, 0x01 );
  MyFsmc::writeReg( 0xD413, 0x54 );
  MyFsmc::writeReg( 0xD414, 0x01 );
  MyFsmc::writeReg( 0xD415, 0x82 );
  MyFsmc::writeReg( 0xD416, 0x01 );
  MyFsmc::writeReg( 0xD417, 0xCA );
  MyFsmc::writeReg( 0xD418, 0x02 );
  MyFsmc::writeReg( 0xD419, 0x00 );
  MyFsmc::writeReg( 0xD41A, 0x02 );
  MyFsmc::writeReg( 0xD41B, 0x01 );
  MyFsmc::writeReg( 0xD41C, 0x02 );
  MyFsmc::writeReg( 0xD41D, 0x34 );
  MyFsmc::writeReg( 0xD41E, 0x02 );
  MyFsmc::writeReg( 0xD41F, 0x67 );
  MyFsmc::writeReg( 0xD420, 0x02 );
  MyFsmc::writeReg( 0xD421, 0x84 );
  MyFsmc::writeReg( 0xD422, 0x02 );
  MyFsmc::writeReg( 0xD423, 0xA4 );
  MyFsmc::writeReg( 0xD424, 0x02 );
  MyFsmc::writeReg( 0xD425, 0xB7 );
  MyFsmc::writeReg( 0xD426, 0x02 );
  MyFsmc::writeReg( 0xD427, 0xCF );
  MyFsmc::writeReg( 0xD428, 0x02 );
  MyFsmc::writeReg( 0xD429, 0xDE );
  MyFsmc::writeReg( 0xD42A, 0x02 );
  MyFsmc::writeReg( 0xD42B, 0xF2 );
  MyFsmc::writeReg( 0xD42C, 0x02 );
  MyFsmc::writeReg( 0xD42D, 0xFE );
  MyFsmc::writeReg( 0xD42E, 0x03 );
  MyFsmc::writeReg( 0xD42F, 0x10 );
  MyFsmc::writeReg( 0xD430, 0x03 );
  MyFsmc::writeReg( 0xD431, 0x33 );
  MyFsmc::writeReg( 0xD432, 0x03 );
  MyFsmc::writeReg( 0xD433, 0x6D );
  MyFsmc::writeReg( 0xD500, 0x00 );
  MyFsmc::writeReg( 0xD501, 0x33 );
  MyFsmc::writeReg( 0xD502, 0x00 );
  MyFsmc::writeReg( 0xD503, 0x34 );
  MyFsmc::writeReg( 0xD504, 0x00 );
  MyFsmc::writeReg( 0xD505, 0x3A );
  MyFsmc::writeReg( 0xD506, 0x00 );
  MyFsmc::writeReg( 0xD507, 0x4A );
  MyFsmc::writeReg( 0xD508, 0x00 );
  MyFsmc::writeReg( 0xD509, 0x5C );
  MyFsmc::writeReg( 0xD50A, 0x00 );
  MyFsmc::writeReg( 0xD50B, 0x81 );

  MyFsmc::writeReg( 0xD50C, 0x00 );
  MyFsmc::writeReg( 0xD50D, 0xA6 );
  MyFsmc::writeReg( 0xD50E, 0x00 );
  MyFsmc::writeReg( 0xD50F, 0xE5 );
  MyFsmc::writeReg( 0xD510, 0x01 );
  MyFsmc::writeReg( 0xD511, 0x13 );
  MyFsmc::writeReg( 0xD512, 0x01 );
  MyFsmc::writeReg( 0xD513, 0x54 );
  MyFsmc::writeReg( 0xD514, 0x01 );
  MyFsmc::writeReg( 0xD515, 0x82 );
  MyFsmc::writeReg( 0xD516, 0x01 );
  MyFsmc::writeReg( 0xD517, 0xCA );
  MyFsmc::writeReg( 0xD518, 0x02 );
  MyFsmc::writeReg( 0xD519, 0x00 );
  MyFsmc::writeReg( 0xD51A, 0x02 );
  MyFsmc::writeReg( 0xD51B, 0x01 );
  MyFsmc::writeReg( 0xD51C, 0x02 );
  MyFsmc::writeReg( 0xD51D, 0x34 );
  MyFsmc::writeReg( 0xD51E, 0x02 );
  MyFsmc::writeReg( 0xD51F, 0x67 );
  MyFsmc::writeReg( 0xD520, 0x02 );
  MyFsmc::writeReg( 0xD521, 0x84 );
  MyFsmc::writeReg( 0xD522, 0x02 );
  MyFsmc::writeReg( 0xD523, 0xA4 );
  MyFsmc::writeReg( 0xD524, 0x02 );
  MyFsmc::writeReg( 0xD525, 0xB7 );
  MyFsmc::writeReg( 0xD526, 0x02 );
  MyFsmc::writeReg( 0xD527, 0xCF );
  MyFsmc::writeReg( 0xD528, 0x02 );
  MyFsmc::writeReg( 0xD529, 0xDE );
  MyFsmc::writeReg( 0xD52A, 0x02 );
  MyFsmc::writeReg( 0xD52B, 0xF2 );
  MyFsmc::writeReg( 0xD52C, 0x02 );
  MyFsmc::writeReg( 0xD52D, 0xFE );
  MyFsmc::writeReg( 0xD52E, 0x03 );
  MyFsmc::writeReg( 0xD52F, 0x10 );
  MyFsmc::writeReg( 0xD530, 0x03 );
  MyFsmc::writeReg( 0xD531, 0x33 );
  MyFsmc::writeReg( 0xD532, 0x03 );
  MyFsmc::writeReg( 0xD533, 0x6D );
  MyFsmc::writeReg( 0xD600, 0x00 );
  MyFsmc::writeReg( 0xD601, 0x33 );
  MyFsmc::writeReg( 0xD602, 0x00 );
  MyFsmc::writeReg( 0xD603, 0x34 );
  MyFsmc::writeReg( 0xD604, 0x00 );
  MyFsmc::writeReg( 0xD605, 0x3A );
  MyFsmc::writeReg( 0xD606, 0x00 );
  MyFsmc::writeReg( 0xD607, 0x4A );
  MyFsmc::writeReg( 0xD608, 0x00 );
  MyFsmc::writeReg( 0xD609, 0x5C );
  MyFsmc::writeReg( 0xD60A, 0x00 );
  MyFsmc::writeReg( 0xD60B, 0x81 );

  MyFsmc::writeReg( 0xD60C, 0x00 );
  MyFsmc::writeReg( 0xD60D, 0xA6 );
  MyFsmc::writeReg( 0xD60E, 0x00 );
  MyFsmc::writeReg( 0xD60F, 0xE5 );
  MyFsmc::writeReg( 0xD610, 0x01 );
  MyFsmc::writeReg( 0xD611, 0x13 );
  MyFsmc::writeReg( 0xD612, 0x01 );
  MyFsmc::writeReg( 0xD613, 0x54 );
  MyFsmc::writeReg( 0xD614, 0x01 );
  MyFsmc::writeReg( 0xD615, 0x82 );
  MyFsmc::writeReg( 0xD616, 0x01 );
  MyFsmc::writeReg( 0xD617, 0xCA );
  MyFsmc::writeReg( 0xD618, 0x02 );
  MyFsmc::writeReg( 0xD619, 0x00 );
  MyFsmc::writeReg( 0xD61A, 0x02 );
  MyFsmc::writeReg( 0xD61B, 0x01 );
  MyFsmc::writeReg( 0xD61C, 0x02 );
  MyFsmc::writeReg( 0xD61D, 0x34 );
  MyFsmc::writeReg( 0xD61E, 0x02 );
  MyFsmc::writeReg( 0xD61F, 0x67 );
  MyFsmc::writeReg( 0xD620, 0x02 );
  MyFsmc::writeReg( 0xD621, 0x84 );
  MyFsmc::writeReg( 0xD622, 0x02 );
  MyFsmc::writeReg( 0xD623, 0xA4 );
  MyFsmc::writeReg( 0xD624, 0x02 );
  MyFsmc::writeReg( 0xD625, 0xB7 );
  MyFsmc::writeReg( 0xD626, 0x02 );
  MyFsmc::writeReg( 0xD627, 0xCF );
  MyFsmc::writeReg( 0xD628, 0x02 );
  MyFsmc::writeReg( 0xD629, 0xDE );
  MyFsmc::writeReg( 0xD62A, 0x02 );
  MyFsmc::writeReg( 0xD62B, 0xF2 );
  MyFsmc::writeReg( 0xD62C, 0x02 );
  MyFsmc::writeReg( 0xD62D, 0xFE );
  MyFsmc::writeReg( 0xD62E, 0x03 );
  MyFsmc::writeReg( 0xD62F, 0x10 );
  MyFsmc::writeReg( 0xD630, 0x03 );
  MyFsmc::writeReg( 0xD631, 0x33 );
  MyFsmc::writeReg( 0xD632, 0x03 );
  MyFsmc::writeReg( 0xD633, 0x6D );

  MyFsmc::writeReg( 0xF000, 0x55 );
  MyFsmc::writeReg( 0xF001, 0xAA );
  MyFsmc::writeReg( 0xF002, 0x52 );
  MyFsmc::writeReg( 0xF003, 0x08 );
  MyFsmc::writeReg( 0xF004, 0x00 );

  MyFsmc::writeReg( 0xB100,  0xCC );
  MyFsmc::writeReg( 0xB101,  0x00 );

  MyFsmc::writeReg( 0xB600, 0x05 );

  MyFsmc::writeReg( 0xB700, 0x70 );
  MyFsmc::writeReg( 0xB701, 0x70 );

  MyFsmc::writeReg( 0xB800, 0x01 );
  MyFsmc::writeReg( 0xB801, 0x03 );
  MyFsmc::writeReg( 0xB802, 0x03 );
  MyFsmc::writeReg( 0xB803, 0x03 );

  MyFsmc::writeReg( 0xBC00, 0x02 );
  MyFsmc::writeReg( 0xBC01, 0x00 );
  MyFsmc::writeReg( 0xBC02, 0x00 );

  MyFsmc::writeReg( 0xC900, 0xD0 );
  MyFsmc::writeReg( 0xC901, 0x02 );
  MyFsmc::writeReg( 0xC902, 0x50 );
  MyFsmc::writeReg( 0xC903, 0x50 );
  MyFsmc::writeReg( 0xC904, 0x50 );
  MyFsmc::writeReg( 0x3500, 0x00 );
  MyFsmc::writeReg( 0x3A00, 0x55 );

  MyFsmc::writeCommand( 0x1100 );
  HAL_Delay( 1 );

  setDefaultDisplayOrientation();
  MyFsmc::writeCommand( CMD_TURN_DISPLAY_ON );
  turnBackLight( true );
}

/*
void LcdAndTouch::init_Nt35510()
{
  resetSpi();
  spi.selectLcd();
  spi.enableSPI_ifNotEnabled();

  // Software Reset
  //spi.sendCommand( CMD_SOFTWARE_RESET );
  //HAL_Delay( 200 ); // 150?


  spi.sendCommand( 0xF0 ); // LV2:  Page 1 enable
  {
    u8 data[] = { 0x55, 0xAA, 0x52, 0x08, 0x01 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB0 ); // AVDD: 5.2V
  {
    u8 data[] = { 0x03, 0x03, 0x03 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB6 ); // AVDD: Ratio
  {
    u8 data[] = { 0x46, 0x46, 0x46 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB1 ); // AVEE: -5.2V
  {
    u8 data[] = { 0x03, 0x03, 0x03 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB7 ); // AVEE: Ratio
  {
    u8 data[] = { 0x36, 0x36, 0x36 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB2 ); // VCL: -2.5V
  {
    u8 data[] = { 0x00, 0x00, 0x02 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB8 ); // VCL: Ratio
  {
    u8 data[] = { 0x26, 0x26, 0x26 };
    spi.sendDataArray( sizeof( data ), data );
  }

  commandWithData( 0xBF, 0x01 ); // VGH: 15V (Free Pump)

  spi.sendCommand( 0xB3 );
  {
    u8 data[] = { 0x09, 0x09, 0x09 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB9 ); // VGH: Ratio
  {
    u8 data[] = { 0x36, 0x36, 0x36 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB5 ); // VGL_REG: -10V
  {
    u8 data[] = { 0x08, 0x08, 0x08 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBA ); // VGLX: Ratio
  {
    u8 data[] = { 0x26, 0x26, 0x26 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBC ); // VGMP/VGSP: 4.5V/0V
  {
    u8 data[] = { 0x00, 0x80, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBD ); // VGMN/VGSN:-4.5V/0V
  {
    u8 data[] = { 0x00, 0x80, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBE ); // VCOM: -1.325V
  {
    u8 data[] = { 0x00, 0x50 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // ------------------------------------------------------------------------------ Proprietary DCS Initialization
  spi.sendCommand( 0xF0 ); // LV2: Page 0 enable
  {
    u8 data[] = { 0x55, 0xAA, 0x52, 0x08, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB1 ); // Display optional control
  {
    u8 data[] = { 0xFC, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  commandWithData( 0xB6, 0x03 ); // Set source output data hold time
  commandWithData( 0xB5, 0x51 ); // Display resolution control

  spi.sendCommand( 0xB7 ); // Gate EQ control
  {
    u8 data[] = { 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB8 ); // Src EQ control(Mode2)
  {
    u8 data[] = { 0x01, 0x02, 0x02, 0x02 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBC );
  {
    u8 data[] = { 0x00, 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xCC );
  {
    u8 data[] = { 0x03, 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  commandWithData( 0xBA, 0x01 );

  // Add a delay, otherwise MADCTL not taken
  HAL_Delay( 200 );

  applyOrientation(); // 0 parameters for CMD_MEMORY_DISPLAY_CONTROL !!???

  // Exit Sleep
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 120 );

  // Set Pixel color format to RGB565
  spi.sendCommand( CMD_PIXEL_FORMAT );
  {
    u8 data[] = { 0x55 };
    spi.sendDataArray( sizeof( data ), data );
  }



  // CABC : Content Adaptive Backlight Control section start
  commandWithData( 0x51, 0x7F ); // Write display brightness. Default is 0 (lowest Brightness], 0xFF is highest Brightness, try 0x7F : intermediate value.

  commandWithData( 0x53, 0x2C ); // Write CTRL display. Default is 0, try 0x2C - Brightness Control Block, Display Dimming & BackLight on.

  commandWithData( 0x55, 0x02 ); // Write content adaptative brightness control. Default is 0, try 0x02 - image Content based Adaptive Brightness [Still Picture].

  commandWithData( 0x5E, 0xFF ); // Write CABC minimum brightness. Default is 0 (lowest Brightness], 0xFF is highest Brightness.

  //
  commandWithData( CMD_TURN_DISPLAY_ON, 0x00 ); // Display on

  commandWithData( CMD_MEMORY_WRITE, 0x00 ); // Memory write. This initiates frame write via other DSI commands sent by.


  // Turn Display ON
  //spi.sendCommand( CMD_TURN_DISPLAY_ON );

  // MADCTL
  //applyOrientation();

  //
  spi.releaseLcd();
}
*/

#endif // USE_NT35510
