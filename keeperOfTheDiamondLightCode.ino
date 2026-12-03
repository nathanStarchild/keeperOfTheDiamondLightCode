#define CONFIG_LWIP_MAX_SOCKETS 16

#define FASTLED_INTERRUPT_RETRY_COUNT 0
#define FASTLED_ESP32_I2S true
// #define FASTLED_ALLOW_INTERRUPTS 0
#include <FastLED.h>
FASTLED_USING_NAMESPACE

#include "messageTypes.h"
#include "millitimer.h"
#include "pleiadianPalettes.h"
#include "pleiadianPatterns.h"
#include "mg_palettes.h"

MilliTimer boredTimer(11 * 60000); //bored timer, change if no messages or controller input

bool debugging = false;
uint16_t aoIndex = 0;
uint16_t frameCount = 0;
uint16_t stepRate = 1;
uint16_t oldStepRate = stepRate;
uint8_t fadeRate = 100;
bool controllerEnabled = true;
bool messagingEnabled = true;
bool holdingPatternLockdown = false;
int launchProgress = 0;
bool stepRateLocked = false;
bool fadeRateLocked = false;
bool brightnessLocked = false;
bool paletteLocked = false;
bool *locks[] = {
  &stepRateLocked,//0
  &fadeRateLocked,//1
  &brightnessLocked,//2
  &paletteLocked,//3
};

bool alone = true;
uint8_t stripSpacing = 4;


//======== NETWORKING =========
//#define NO_RELAYER
bool noRelayer = true;
//  #include "server.h"
//#include "relayer.h"
 #include "client.h"
//#include "meshNode.h"
// #include "meshBridge.h"
// #include "theBridge.h"
//======== END NETWORKING =========

//======== INSTALLATIONS =========
//#include "undertow.h"

//AfrikaBurn
//#include "costumeString.h"
// #include "moonBeam.h"
//#include "bikeLights.h"

//Antarean Pyramid
// #include "antares_v4.h"
// #include "antares1.h"
//#include "antares2.h"
//#include "antares3.h"
// #include "antaresTop.h"
// #include "octahedron.h"
//#include "hexBase.h"
//#include "hexBaseFull.h"
//#include "tester.h"
//#include "bigPyramid.h"
//#include "bigBase.h"
//#include "antares_v4_a.h"
//#include "antares_v4_b.h"
//#include "antares_v4_c.h"
//#include "theBase_b.h"
//#include "antares_octa.h"

//Five Elements Orrery
#include "orrerySwing.h"
//#include "outerLegs.h"
//#include "innerLegs.h"
// #include "air.h"
// #include "water.h"
//#include "earth.h"
//#include "fire.h"
//#include "metal.h"

// Mardi Gras
//#include "esp8266Test.h"
// #include "mg_pyramid_top.h"
// #include "mg_pyramid_sides.h"
// #include "mg_pyramid_wash.h"
// #include "mg_truck.h"
// #include "mg_burn_barrels.h"
//  #include "mg_lantern.h"
// #include "mg_lantern_0.h"
// #include "mg_lantern_1.h"
// #include "mg_lantern_2.h"
// #include "mg_lantern_3.h"
// #include "mg_lantern_4.h"
// #include "mg_lantern_5.h"
// #include "mg_lantern_6.h"
// #include "mg_lantern_7.h"
// #include "mg_lantern_8.h"
// #include "mg_lantern_9.h"
// #include "mg_doof_stick_0.h"
// #include "mg_doof_stick_1.h"
// #include "mg_doof_stick_2.h"
// #include "mg_doof_stick_3.h"
// #include "mg_doof_stick_4.h"
// #include "mg_doof_stick_5.h"
// #include "mg_doof_stick_6.h"
// #include "mg_doof_stick_7.h"
// #include "mg_doof_stick_8.h"
// #include "mg_doof_stick_9.h"
// #include "mg_doof_stick_10.h"

//Light paintings
//#include "lightPainting1.h"
//#include "lightPainting2.h"
//#include "lightPainting3.h"
//#include "lightPainting4.h"
//#include "lightPainting5.h"

//#include "drumRoof.h"
//#include "thePyramid.h"
//#include "theTower.h"
//#include "theMoon.h"
//#include "djDome.h"
//#include "dooMnBloom.h"
//#include "theDome.h"

//#include "tetrahedron.h"
// #include "theDome.h"

// Lyrelight
//#include "lyrelightRoof.h"

//#include "lamp1.h"
//#include "serverOfTheDiamondLightNetwork.h"
// #include "hotJam.h"
// #include "miniPyramid.h"
// #include "piCostume.h"
//#include "hexBase.h"
//#include "christmas.h"
//#include "tarpPalace.h"
//#include "theRafters.h"
//#include "roller.h"
//#include "aerials1.h"
//#include "aerials2.h"

//#include "strangerWall.h"
//#include "strangerRoof.h"


const uint16_t enlightenTime = 60000; //ms
#define ZOOM_INTERVAL 6000
MilliTimer zoomTimer(ZOOM_INTERVAL); //1000 seconds
MilliTimer returnTimer(10000);
//MilliTimer boredTimer(11 * 60000); //bored timer, change if no messages or controller input
MilliTimer enlightenment(enlightenTime); //enlightenment button hold time
MilliTimer paletteBlendTimer(22); //how often to perform palette blending steps when moving to new palette
MilliTimer paletteCycleTimer(1 * 20000); // how often to move to the next palette
MilliTimer nodeCountTimer(2000); //how long the nodeCount pattern runs for. This will be set accordingly each time nodeCount changes
MilliTimer frameTimer(22);
MilliTimer fpsTimer(3000);


const float PHI = 1.61803398875;
uint8_t primes[4] = {5, 3, 2, 1};
uint8_t sPrimes[9] = {2, 3, 5, 7, 11, 13, 17, 19, 23};
uint8_t pPrimes[5] = {11, 7, 5, 3, 2};
const float fib =  1.61803;


uint16_t nX(uint8_t n, int x);



#include "rippler.h"
const uint8_t nRipples = 10;
uint8_t nRipplesEnabled = 0;
Rippler ripples[nRipples];

#include "spiraliser.h"
Spiraliser spiral;

void setup() {
    Serial.begin(9600);
    Serial.println("hello");
    #ifdef ROLE
    Serial.println(ROLE);
    #endif
    #ifdef NUMBER
    Serial.println(NUMBER);
    #endif
    elementSetup();
    wsSetup();

    randomSeed(analogRead(A0));

    returnTimer.stopTimer();

    currentBlending = LINEARBLEND;
    currentPalette = participation_gp;
    targetPalette = participation_gp;
    stepRate = 1;
    patternsOff();
    doubleRainbow();
    setStepRate(1);
    // antsMode();
    // mainState.noise.enabled = true;
    mainState.noiseFade.enabled = false;
//    mainState.blendwave.enabled = true;
//    mainState.noise2D.enabled = true;

    // flashGrid();
    // upset_mainState();
    // noiseTest();
    // noiseFader();
    //test nodeCount
    oldStepRate = stepRate;
    // mainState.nodeCount.enabled = true;
    // mainState.nodeCount.plength = 5;
    // mainState.nodeCount.pspeed = 50;
    // mainState.nodeCount.decay = 50;
    // nodeCountTimer.setInterval(mainState.nodeCount.decay * 10 * mainState.nodeCount.plength);
    // nodeCountTimer.resetTimer();


    #ifdef ROLE
    if (strcmp(ROLE, "lantern") == 0 || strcmp(ROLE, "doofStick") == 0) {
      #ifdef NUMBER
      set_mg_palette(NUMBER);
      #endif
      paletteLocked = true;
      patternsOff();
      mainState.noise.enabled = true;
    }
    if (strcmp(ROLE, "burnBarrels") == 0) {
      patternsOff();
      fireMode();
      setStepRate(1);
      stepRateLocked = true;
    }
    #endif
    Serial.print("Free heap: ");
    Serial.println(ESP.getFreeHeap());
}


void loop(){
    if ( frameTimer.isItTime()) {
      if (fpsTimer.isItTime()) {
        Serial.print("frame time:");
        Serial.print(frameTimer.elapsed());
        Serial.println();
        fpsTimer.resetTimer();
      }
      frameTimer.resetTimer();
//    if ( true ) {
//        glitchPixel(LEDS_OUTPUT1 + 72);
//    }
      blendFrames();
      #ifdef LEDS_PER_PIXEL
      computeWashPixels();
      #endif
      // Serial.print("LED[0]: "); Serial.println(outLeds[0].r);
      // Serial.print("LED[50]: "); Serial.println(outLeds[50].r);
      // noInterrupts();
      FastLED.show();
      // interrupts();
      mainState.stale = true;
    }

    wsLoop();

    #ifdef ELEMENT_LOOP
    elementLoop();
    #endif

    if (mainState.stale) {
      updatePatterns(); //fill the buffer up with the next lot of patterns.
    }

    if (paletteBlendTimer.isItTime()) {//blend to the new palette palette
        uint8_t maxChanges = 48;
        nblendPaletteTowardPalette(currentPalette, targetPalette, maxChanges);
        paletteBlendTimer.resetTimer();
    }  

    // if (paletteCycleTimer.isItTime()){
    //   next_mg_palette();
    //   paletteCycleTimer.resetTimer();
    // }

    if (nothingIsOn()) {
        Serial.println("Nothing is on");
        shootingStars();
    } else {

      // if (fpsTimer.isItTime()) {
      //   whatIsOn();
      //   fpsTimer.resetTimer();
      // }
    }

    if (alone) {
      dontGetBored();
    }

    if (returnTimer.isItTime()) {
      #ifdef ROLE
        Serial.println("Returning to primary operation");
        if (strcmp(ROLE, "lantern") == 0 || strcmp(ROLE, "doofStick") == 0) {
          paletteLocked = false;
          #ifdef NUMBER
          set_mg_palette(NUMBER);
          #endif
          paletteLocked = true;
        }
        if (strcmp(ROLE, "burnBarrels") == 0) {
          patternsOff();
          fireMode();
          stepRateLocked = false;
          setStepRate(1);
          stepRateLocked = true;
        }
      #endif
      returnTimer.stopTimer();
    }
}

void setStepRate(uint16_t rate) {
  oldStepRate = stepRate;
  if (!stepRateLocked) {
    stepRate = max((uint16_t)1, rate);
  }
}

void setFadeRate(uint16_t rate) {
  if (!fadeRateLocked) {
    fadeRate = max((uint16_t)1, rate);
  }
}

void blendFrames(){
  uint8_t ratio;
  if (stepRate > 1) {
    uint8_t linearRatio = map(frameCount % stepRate, 0, stepRate-1, 0, 255);
    ratio = ease8InOutQuad(linearRatio);
    // ratio = map(frameCount % stepRate, 0, stepRate-1, 1, 255);
  } else {
    ratio = 0;
  }
    
  for (int i = 0; i < NUM_LEDS; i++) {
    outLeds[i] = blend( oldLeds[i], leds[i], ratio );
    // outLeds[i] = leds[i];
  }
}

CRGB averageColour(CRGB *ledsIn, int count) {
    int32_t x = 0, y = 0;       // hue vector sum
    uint32_t sumV = 0;
    uint32_t sumS = 0;

    for (int i = 0; i < count; i++) {
        CHSV hsv = rgb2hsv_approximate(ledsIn[i]);

        // convert hue to angle in radians
        float angle = (hsv.h / 255.0f) * 2.0f * PI;
        x += cosf(angle) * 256;  // scale to integer-ish
        y += sinf(angle) * 256;

        sumV += hsv.v;
        sumS += hsv.s;
    }

    // compute average hue
    float avgAngle = atan2f((float)y, (float)x);
    if (avgAngle < 0) avgAngle += 2.0f * PI; // keep positive

    CHSV avgHSV;
    avgHSV.h = (uint8_t)((avgAngle / (2.0f * PI)) * 255.0f);
    avgHSV.v = sumV / count;
    avgHSV.s = sumS / count; // or 255 for full saturation

    CRGB avgRGB;
    hsv2rgb_rainbow(avgHSV, avgRGB);
    return avgRGB;
}

#ifdef LEDS_PER_PIXEL
void computeWashPixels() {
    int numWashes = NUM_LEDS / LEDS_PER_PIXEL;
    for (int i = 0; i < numWashes; i++) {
        // targetLeds[i] = averageColour(
        //     &outLeds[i * LEDS_PER_PIXEL],  // Use blended output, not raw leds
        //     LEDS_PER_PIXEL
        // );
        targetLeds[i] = outLeds[i+1];
    }
    // Serial.printf("%d, %d, %d\n", targetLeds[0].r, targetLeds[0].g, targetLeds[0].b);
    // Serial.println("");
}
#endif

void upset_mainState() {
    //randomise wave, tail, breathe, hue=0, patternStep=0
    //add faderate
    nextPalette();
    patternsOff();
    setFadeRate(random8(10, 240));
        //  stepRate = max(1, random8(0, 15) - 10);
    setStepRate(random8(2, 8));

    mainState.hue = 0;
    mainState.patternStep = 0;

    mainState.tail.enabled = (random8() > 180);
    mainState.tail.plength = random(20, 120);
    mainState.tail.pspeed = random(0, 6) - 3;
    if (mainState.tail.pspeed == 0) {
        mainState.tail.pspeed = 1;
    }

    mainState.glitter.enabled = (random8() > 180);
    mainState.glitter.plength = random8();
    mainState.glitter.pspeed = random8(1, 20);
    mainState.glitter.decay = random8();

    mainState.rain.enabled = (random8() > 140);
    mainState.rain.plength = random8(3, 30);
    mainState.rain.pspeed = random8(10, 50);

    mainState.ripple.enabled = (random8() > 160);
    setNRipples(random8(1, nRipples));

    mainState.blendwave.enabled =  (random8() > 196);

    mainState.ants.enabled = (random8() > 156);
    mainState.ants.pspeed = ((random8(0, 33)) % 21) + 1;
    mainState.ants.plength = random8(1, 57);
    mainState.glitter.decay = random8();

    mainState.spiral.enabled = (random8() > 200);

    
    mainState.rainbow.enabled = (random8() > 190);
    mainState.rainbow.pspeed = random8(1, 10);
    mainState.rainbow.plength = random8(1, 10);

    
    mainState.noise.enabled = (random8() > 200);
    mainState.noise.plength = random8(1, 30);
    mainState.noise.pspeed = random8(1, 5);
    
    mainState.noiseFade.enabled = (random8() > 120);
    mainState.noiseFade.plength = random8(1, 33);
    mainState.noiseFade.pspeed = random8(1, 10);

    mainState.theVoid.enabled = (random8() > 100);
    mainState.theVoid.plength = random8(20, 255);
    mainState.theVoid.pspeed = random8(1, 10);
    mainState.theVoid.decay = random8(20, 255);

    mainState.theBlob.enabled = (random8() > 90);
    mainState.theBlob.plength = random8(20, 255);
    mainState.theBlob.pspeed = random8(1, 10);
    mainState.theBlob.decay = random8(20, 255);
    if (debugging){
        printCurrentState();
    }
}

void mg_random() {
    //randomise wave, tail, breathe, hue=0, patternStep=0
    //add faderate
    patternsOff();
    setFadeRate(random8(10, 240));
        //  stepRate = max(1, random8(0, 15) - 10);
    setStepRate(random8(1, 4));
    // next_mg_palette();

    mainState.hue = 0;
    mainState.patternStep = 0;

    mainState.tail.enabled = (random8() > 180);
    mainState.tail.plength = random(20, 120);
    mainState.tail.pspeed = random(0, 6) - 3;
    if (mainState.tail.pspeed == 0) {
        mainState.tail.pspeed = 1;
    }

    mainState.glitter.enabled = (random8() > 180);
    mainState.glitter.plength = random8();
    mainState.glitter.pspeed = random8(1, 20);
    mainState.glitter.decay = random8();

    mainState.rain.enabled = (random8() > 140);
    mainState.rain.plength = random8(3, 30);
    mainState.rain.pspeed = random8(10, 50);

    mainState.ripple.enabled = (random8() > 160);
    setNRipples(random8(1, nRipples));

    mainState.blendwave.enabled =  (random8() > 196);

    mainState.ants.enabled = (random8() > 156);
    mainState.ants.pspeed = ((random8(0, 33)) % 21) + 1;
    mainState.ants.plength = random8(1, 57);
    mainState.glitter.decay = random8();

    #ifndef ESP8266
    mainState.spiral.enabled = (random8() > 200);
    #endif
        
    mainState.noise.enabled = (random8() > 200);
    mainState.noise.plength = random8(1, 50);
    mainState.noise.pspeed = random8(1, 10);
    
    mainState.noiseFade.enabled = (random8() > 200);
    mainState.noiseFade.plength = random8(1, 50);
    mainState.noiseFade.pspeed = random8(1, 20);

    mainState.theVoid.enabled = (random8() > 100);
    mainState.theVoid.plength = random8(20, 255);
    mainState.theVoid.pspeed = random8(1, 10);
    mainState.theVoid.decay = random8(20, 255);

    mainState.theBlob.enabled = (random8() > 199);
    mainState.theBlob.plength = random8(20, 255);
    mainState.theBlob.pspeed = random8(1, 10);
    mainState.theBlob.decay = random8(20, 255);
    if (debugging){
        printCurrentState();
    }
}

void mg_noise_party() {
  #ifdef ROLE
  if (strcmp(ROLE, "burnBarrels") == 0) {
    return;
  }
  #endif
  patternsOff();
  setStepRate(1);
  next_mg_palette();
  mainState.noise.enabled = true;
  mainState.noise.plength = 37;
  mainState.noise.pspeed = 16;
  mainState.noiseFade.enabled = true;
  mainState.noiseFade.plength = 27;
  mainState.noiseFade.pspeed = 22;
  mainState.theVoid.enabled = true;
  mainState.theVoid.pspeed = 10;
  mainState.theVoid.plength = 75;

}

void mg_blob() {
  #ifdef ROLE
  if (strcmp(ROLE, "burnBarrels") == 0) {
    return;
  }
  #endif
  patternsOff();
  setStepRate(1);
  next_mg_palette();
  mainState.theBlob.enabled = true;
  mainState.theBlob.plength = 37;
  mainState.theBlob.pspeed = 16;
  mainState.theBlob.decay = 22;
  mainState.rain.enabled = true;
  mainState.rain.plength = 9;
  mainState.ripple.enabled = true;
  mainState.theVoid.enabled = true;

}


void holdingPatternMode(uint8_t n) {
  if (n == 0) {
    upset_mainState();
    holdingPatternLockdown = false;
    controllerEnabled = true;
  } else {
    //go into holding pattern, disable all other patterns
    mainState.patternStep = 0;
    patternsOff();
    stepRate = 1;
    mainState.holdingPattern.enabled = true;
    holdingPatternLockdown = true;
    controllerEnabled = false;
  }
}

void tripperTrapMode() {
    //wave, tail, breathe, hue=0, patternStep=0
    patternsOff();
    mainState.hue = 0;
    mainState.patternStep = 0;
    setStepRate(random8(1, 5));

    mainState.wave.enabled = true; //wave is now for tripper trap mode only
    mainState.wave.plength = random8(1, 5);
    mainState.wave.pspeed = random8(1, 10);


    mainState.tail.enabled = true;
    mainState.tail.plength = random(20, 120);
    mainState.tail.pspeed = (int) (random(0, 30) - 15) / 12;

    mainState.breathe.enabled = (random8() > 50);
    mainState.breathe.plength = random8(50, 240);
    mainState.breathe.pspeed = random8(10, 30);
    
    mainState.noiseFade.enabled = true;
    mainState.noiseFade.plength = random8(1, 30);
    mainState.noiseFade.pspeed = random8(1, 10);

}

void tranquilityMode() {
  #ifdef ROLE
  if (strcmp(ROLE, "burnBarrels") == 0) {
    fireMode();
    return;
  }
  #endif
    patternsOff();
//    targetPalette = OceanColors_p;
//    paletteCycleIndex = 0;
    nextPalette();
    mainState.rain.enabled = true;
    mainState.rain.decay = 100;
    mainState.rain.pspeed = 50;
    mainState.rain.plength = stripLength/11;
    setStepRate(5);
    setFadeRate(50);
}

void shootingStars() {
  #ifdef ROLE
  if (strcmp(ROLE, "burnBarrels") == 0) {
    fireMode();
    return;
  }
  #endif
    patternsOff();
    setNRipples(1);
    mainState.ripple.enabled = true;
    setStepRate(3);
    setFadeRate(50);
}

void rippleGeddon() {
    patternsOff();
    mainState.ripple.enabled = true;
    setStepRate(7);
    setFadeRate(20);
    setNRipples(9);
//    targetPalette = Alive_And_Kicking_gp;  
    nextPalette();
}

void tailTime() {
  patternsOff();
  mainState.tail.enabled = true;
  mainState.tail.plength = stripLength + 5;
  mainState.tail.pspeed = 1;
  mainState.glitter.enabled = true;
  mainState.glitter.plength = random8(50, 255);
  // mainState.glitter.plength = (int) random(0, 2) - 1;
  //  mainState.rainbow.enabled = true;
  mainState.noiseFade.enabled = true;
  mainState.noiseFade.plength = random8(1, 30);
  mainState.noiseFade.pspeed = random8(1, 10);
  mainState.theBlob.enabled = true;
  mainState.theBlob.plength = random8(10, 255);
  mainState.theBlob.pspeed = random8(1, 20);
  mainState.theBlob.decay = random8(20, 255);
  setStepRate(2);
  setFadeRate(10);
  nextPalette();
}

void blender() {
  patternsOff();
  mainState.blendwave.enabled = true;
  mainState.rain.enabled = true;
  mainState.rain.plength = random8(3, 30);
  mainState.rain.pspeed = random8(10, 50);
  mainState.tail.enabled = true;
  mainState.tail.plength = 22;
  mainState.tail.pspeed = 1;
  mainState.theVoid.enabled = true;
  mainState.theVoid.plength = random8(20, 255);
  mainState.theVoid.decay = random8(20, 255);
  mainState.theVoid.pspeed = random8(1, 10);
  setStepRate(3);
  setFadeRate(20);
  nextPalette();
}

void doubleRainbow() {
  #ifdef ROLE
  if (strcmp(ROLE, "burnBarrels") == 0) {
    fireMode();
    return;
  }
  #endif
  patternsOff();
  mainState.rainbow.enabled = true;
  mainState.noiseFade.enabled = true;
  mainState.noiseFade.plength = random8(1, 30);
  mainState.noiseFade.pspeed = random8(1, 10);
  setStepRate(4);
  setFadeRate(100);
}

void rainbowSpiral() {
  patternsOff();
  targetPalette = Sleep_Deprevation_gp;
  mainState.spiral.enabled = true;
  setStepRate(4);
}

void flashGrid() {
  patternsOff();
   mainState.blendwave.enabled = true;
  //  mainState.rainbow.enabled = true;
  mainState.ants.enabled = true;
  mainState.ants.pspeed = 8;
  mainState.ants.plength = 87;
  mainState.noiseFade.enabled = true;
  mainState.noiseFade.plength = random8(1, 30);
  mainState.noiseFade.pspeed = random8(1, 10);
  setStepRate(2);
  nextPalette();
}

void antsMode() {
  #ifdef ROLE
  if (strcmp(ROLE, "burnBarrels") == 0) {
    fireMode();
    return;
  }
  #endif
      patternsOff();
      mainState.ants.enabled = true;
      mainState.ants.plength = 20;
      mainState.ants.pspeed = 8;
      mainState.ants.decay = 150;
      setStepRate(2);
      setFadeRate(100);
}

void noiseTest() {
  patternsOff();
  mainState.noise.enabled = true;
  mainState.noise.plength = random8(1, 40);
  mainState.noise.pspeed = random8(1, 10);
}

void noiseFader() {
  mainState.noiseFade.enabled = !mainState.noiseFade.enabled;
  mainState.noiseFade.plength = random8(1, 15);
  mainState.noiseFade.pspeed = random8(1, 10);
}

void earthMode() {
  targetPalette = ForestColors_p;
  setStepRate(5);
  patternsOff();
  if (element ==  0 || element ==  6 || element ==  1){
    mainState.noise.enabled = true;
    mainState.noise.plength = random8(16,22);
    mainState.noise.pspeed = random8(1, 7);
    mainState.noiseFade.enabled = true;
    mainState.noiseFade.plength = random8(1, 5);
    mainState.noiseFade.pspeed = random8(1, 15);
  }
}

void fireMode() {
  targetPalette = Sunset_Real_gp;
  stepRate = 1;
  patternsOff();
  //if (element ==  0 || element ==  6 || element ==  4){
  if (element ==  0 || element ==  2){
    mainState.fire.enabled = true;
    mainState.fire.pspeed = 30;
    mainState.fire.decay = 20;
  } else if (element ==  4) {
    mainState.fire.enabled = true;
    mainState.fire.pspeed = 20;
    mainState.fire.decay = 60;
    stepRate = 2;
    
  }
}

void waterMode() {
  targetPalette = OceanColors_p;
  stepRate = 1;
  patternsOff();
  if (element ==  0 || element ==  6 || element ==  4){
    tranquilityMode();
    stepRate = 1;
    targetPalette = OceanColors_p;
  }
}

void metalMode() {
  targetPalette = metal_gold_002_gp;
  stepRate = 1;
  patternsOff();
  if (element ==  0 || element ==  5){
    mainState.ripple.enabled = true;
    mainState.metal.enabled = true;
//    mainState.metal.pspeed = num_leds / 10;
    mainState.metal.pspeed = 80;
    mainState.metal.plength = 150;
    stepRate = 4;
  } else if (element ==  6) {
    mainState.glitter.enabled = true;
    mainState.spiral.enabled = true;
    mainState.ripple.enabled = true;
  } else {
    mainState.spiral.enabled = true;
  }
}

void airMode() {
  targetPalette = air_gp;
  stepRate = 2;
  setFadeRate(120);
  patternsOff();
  if (element ==  0 || element ==  6 || element ==  3){
    mainState.air.enabled = true;
    mainState.air.pspeed = random8(2, 7);
    mainState.air.plength = random8(1, 10);
    stepRate = 6;
    setFadeRate(120);
  }
}

void zoomToColour(uint8_t col_idx){
  // currentPalette = mg_palettes[col_idx];
  // targetPalette = mg_palettes[col_idx];
  paletteLocked = false;
  set_mg_palette(col_idx);
  // patternsOff();
  mainState.rainbowZoom.enabled = true;
  mainState.rainbowZoom.plength = 40;
  mainState.rainbowZoom.pspeed = 0;
  mainState.rainbowZoom.decay = principleHue[col_idx];
  zoomTimer.resetTimer();  
}

void nodeCounter(){
  mainState.nodeCount.enabled = true;
  nodeCountTimer.startTimer();
  setStepRate(1);
}

void rollCaller() {
  mainState.rollCall.enabled = true;
  setStepRate(1);

}

void chillPill() {
  patternsOff();
  setStepRate(7);
  next_mg_palette();
  mainState.noise.enabled = true;
  mainState.noise.pspeed = 6;
  mainState.noise.plength = 50;
  mainState.theVoid.enabled = true;
  mainState.theVoid.pspeed = 1;
  mainState.theVoid.plength = 5;
  mainState.theVoid.decay = 118;
  mainState.rain.enabled = true;
  mainState.rain.pspeed = 5;
  mainState.rain.plength = 3;
  mainState.rain.decay = 60;
}

void patternsOff() {
  //turn off all the patterns, turn something on after calling it!
  mainState.wave.enabled = false;
  mainState.tail.enabled = false;
  mainState.breathe.enabled = false;
  mainState.glitter.enabled = false;
  mainState.crazytown.enabled = false;
  mainState.enlightenment.enabled = false;
  mainState.ripple.enabled = false;
  mainState.blendwave.enabled = false;
  mainState.rain.enabled = false;
  mainState.holdingPattern.enabled = false;
  mainState.mapPattern.enabled = false;
  mainState.paletteDisplay.enabled = false;
  mainState.sweep.enabled = false;
  mainState.skaters.enabled = false;
  mainState.ants.enabled = false;
  mainState.houseLights.enabled = false;
  mainState.spiral.enabled = false;
  mainState.rainbow.enabled = false;
  mainState.noise.enabled = false;
  mainState.noiseFade.enabled = false;
  mainState.air.enabled = false;
  mainState.fire.enabled = false;
  mainState.metal.enabled = false;
  mainState.theVoid.enabled = false;
  mainState.theBlob.enabled = false;
  mainState.noise2D.enabled = false;
  mainState.pi.enabled = false;
  mainState.rainbowZoom.enabled = false;
  mainState.nodeCount.enabled = false;
}

bool nothingIsOn() {
  return !(
    mainState.wave.enabled ||
    mainState.tail.enabled ||
    mainState.glitter.enabled ||
    mainState.crazytown.enabled ||
    mainState.enlightenment.enabled ||
    mainState.ripple.enabled ||
    mainState.blendwave.enabled ||
    mainState.rain.enabled ||
    mainState.holdingPattern.enabled ||
    mainState.mapPattern.enabled ||
    mainState.paletteDisplay.enabled ||
    mainState.sweep.enabled ||
    mainState.skaters.enabled ||
    mainState.ants.enabled || 
    mainState.houseLights.enabled ||
    mainState.launch.enabled ||
    mainState.spiral.enabled ||
    mainState.rainbow.enabled ||
    mainState.noise.enabled ||
    mainState.air.enabled ||
    mainState.fire.enabled ||
    mainState.metal.enabled ||
    mainState.theBlob.enabled ||
    mainState.noise2D.enabled ||
    mainState.pi.enabled ||
    mainState.rainbowZoom.enabled ||
    mainState.nodeCount.enabled ||
    mainState.rollCall.enabled
  );
}

void whatIsOn() {
  Serial.println("=== Active Patterns ===");
  int count = 0;
  
  if (mainState.wave.enabled) { Serial.println("- wave"); count++; }
  if (mainState.tail.enabled) { Serial.println("- tail"); count++; }
  if (mainState.glitter.enabled) { Serial.println("- glitter"); count++; }
  if (mainState.crazytown.enabled) { Serial.println("- crazytown"); count++; }
  if (mainState.enlightenment.enabled) { Serial.println("- enlightenment"); count++; }
  if (mainState.ripple.enabled) { Serial.println("- ripple"); count++; }
  if (mainState.blendwave.enabled) { Serial.println("- blendwave"); count++; }
  if (mainState.rain.enabled) { Serial.println("- rain"); count++; }
  if (mainState.holdingPattern.enabled) { Serial.println("- holdingPattern"); count++; }
  if (mainState.mapPattern.enabled) { Serial.println("- mapPattern"); count++; }
  if (mainState.paletteDisplay.enabled) { Serial.println("- paletteDisplay"); count++; }
  if (mainState.sweep.enabled) { Serial.println("- sweep"); count++; }
  if (mainState.skaters.enabled) { Serial.println("- skaters"); count++; }
  if (mainState.ants.enabled) { Serial.println("- ants"); count++; }
  if (mainState.houseLights.enabled) { Serial.println("- houseLights"); count++; }
  if (mainState.launch.enabled) { Serial.println("- launch"); count++; }
  if (mainState.spiral.enabled) { Serial.println("- spiral"); count++; }
  if (mainState.rainbow.enabled) { Serial.println("- rainbow"); count++; }
  if (mainState.noise.enabled) { Serial.println("- noise"); count++; }
  if (mainState.air.enabled) { Serial.println("- air"); count++; }
  if (mainState.fire.enabled) { Serial.println("- fire"); count++; }
  if (mainState.metal.enabled) { Serial.println("- metal"); count++; }
  if (mainState.theBlob.enabled) { Serial.println("- theBlob"); count++; }
  if (mainState.noise2D.enabled) { Serial.println("- noise2D"); count++; }
  if (mainState.pi.enabled) { Serial.println("- pi"); count++; }
  if (mainState.rainbowZoom.enabled) { Serial.println("- rainbowZoom"); count++; }
  if (mainState.nodeCount.enabled) { Serial.println("- nodeCount"); count++; }
  if (mainState.rollCall.enabled) { Serial.println("- rollCall"); count++; }
  
  if (count == 0) {
    Serial.println("(nothing is on)");
  } else {
    Serial.printf("Total: %d patterns active\n", count);
  }
}

void printCurrentState() {
  Serial.println("========== CURRENT STATE ==========");
  Serial.printf("fadeRate: %d\n", fadeRate);
  Serial.printf("stepRate: %d\n", stepRate);
  Serial.printf("brightness: %d\n", FastLED.getBrightness());
  Serial.println();
  
  Serial.println("Active Patterns:");
  bool anyActive = false;
  for (int i = 0; i < nPatterns; i++) {
    if (patternPointers[i]->enabled) {
      anyActive = true;
      Serial.printf("  %s: speed=%d, length=%d, decay=%d", 
                    patternNames[i],
                    patternPointers[i]->pspeed,
                    patternPointers[i]->plength,
                    patternPointers[i]->decay);
      
      // Special case for ripple - count enabled ripples
      if (i == 6) { // ripple is at index 6
        int enabledRippleCount = 0;
        for (int r = 0; r < nRipples; r++) {
          if (ripples[r].enabled) {
            enabledRippleCount++;
          }
        }
        Serial.printf(" (%d/%d ripples active)", enabledRippleCount, nRipples);
      }
      
      Serial.println();
    }
  }
  
  if (!anyActive) {
    Serial.println("  (none)");
  }
  Serial.println("===================================");
}

void nextPalette() {
  if (paletteLocked){
    return;
  }
  paletteCycleIndex = (paletteCycleIndex + 1) % nPalettes;
  targetPalette = cyclePalettes[paletteCycleIndex];
  Serial.printf("palette: %d\n", paletteCycleIndex);
}


void next_mg_palette() {
  if (paletteLocked){
    return;
  }
  paletteCycleIndex = (paletteCycleIndex + 1) % n_mg_palettes;
  targetPalette = mg_palettes[paletteCycleIndex];
  Serial.printf("palette: %d\n", paletteCycleIndex);
}

void setPalette(int n) {
  if (paletteLocked){
    return;
  }
  paletteCycleIndex = n % nPalettes;
  targetPalette = cyclePalettes[paletteCycleIndex];  
}

void set_mg_palette(int n) {
  // if (paletteLocked){
  //   return;
  // }
  paletteCycleIndex = n % n_mg_palettes;
  targetPalette = mg_palettes[paletteCycleIndex];
}

void addRipple() {
  Serial.println("adding ripple");
  if (nRipplesEnabled < nRipples) {
    nRipplesEnabled++;
    for (int i=0; i<nRipplesEnabled; i++) {
      ripples[i].enable();
    }
  } else {
    ripplesOff();
  }
}

void setNRipples(int n) {
  Serial.println("setting ripples");
  if (n > nRipples) {
    n = nRipples;
  }
  nRipplesEnabled = n;
  for (int i=0; i<nRipples; i++) {
    if (i < nRipplesEnabled) {
      ripples[i].enable();
    } else {
      ripples[i].disable();
    }
  }
}

void ripplesOff() {
  for (int i=0; i<nRipples; i++) {
    ripples[i].disable();
  }
  nRipplesEnabled = 0;
  addRipple(); //keep one ripple on
}


void updatePatterns() { //render the next LED state in the buffer using the current state variables.
  frameCount++;
  if (frameCount % stepRate == 0) {
    mainState.patternStep++;
    //    Serial.println(mainState.patternStep);
    if (mainState.patternStep == 65535){
      Serial.println("!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
    }
    //    memcpy(oldLeds, leds, NUM_LEDS);
    for (int i = 0; i < NUM_LEDS; i++) {
      oldLeds[i] = leds[i];
    }
  } else {

    // if (mainState.nodeCount.enabled) {
    //   nodeCount();
    // }
    mainState.stale = false;
    return;
  }
  //  Serial.println("running");
  int i;
  int tailPos;
  CRGB glitterMode = CRGB::White;
  fadeToBlackBy(leds, NUM_LEDS, fadeRate);

  //  if (controllerEnabled) { //maybe change to if (controller_enabled)
  //    paletteFillController();
  //  } else {
  //    redController();
  //  }

  if (mainState.wave.enabled) {
    //update wave
    //speed is hue change
    //length is hue cycle length
    for (i = 0; i < num_leds; i++) {
      leds[i].setHue(((mainState.patternStep % 256) * mainState.wave.pspeed) + (i / mainState.wave.plength));
    }
  }

  if (mainState.blendwave.enabled) {
    paletteBlendwave();
  }

  if (mainState.rainbow.enabled) {
    rainbow();
  }

  if (mainState.noise.enabled) {
    #ifdef TWODEE
      noise2DPattern();
    #else
      noisePattern();
    #endif
  }

  if (mainState.noise2D.enabled) {
    noise2DPattern();
  }

  if (mainState.air.enabled) {
    air();
  }
  
  if (mainState.fire.enabled) {
    Fire2012();
  }

  if (mainState.spiral.enabled) {
    spiral.animate();
  }

  if (mainState.ants.enabled) {
    ants();
  }

  if (mainState.mapPattern.enabled) {
    mapPattern();
  }

  if (mainState.holdingPattern.enabled) {
    holdingPattern();
  }

  if (mainState.ripple.enabled) {
  //    ripple();
    for (int i=0; i<nRipples; i++) {
      if (ripples[i].enabled) {
        //        Serial.printf("ripple " + i);
        ripples[i].animate();
      }
    }
  }

  if (mainState.crazytown.enabled) {
    for (int i=0; i<mainState.crazytown.plength; i++){
      if (random8() < mainState.crazytown.pspeed) {
        leds[random16(num_leds)] = ColorFromPalette(currentPalette, random8(), 250);
      }
    }
  }

  if (mainState.rain.enabled) {
    rain();
  }

  if (mainState.houseLights.enabled) {
    houseLights();
  }
  
  if (mainState.paletteDisplay.enabled && audienceSpot == 4) {
    paletteDesignDisplay();
  }
  
  if (mainState.glitter.enabled) {
    if (mainState.glitter.decay == 0) {
      glitterMode = CRGB::Black;
    } else {
      glitterMode = ColorFromPalette(currentPalette, mainState.glitter.decay, 250);
    }
    if (random8() < mainState.glitter.plength) {
      for (int i=0; i<mainState.glitter.pspeed; i++) {
        leds[ random16(num_leds) ] = ColorFromPalette(currentPalette, random8(), 250);
//        leds[ random16(num_leds) ] = glitterMode;
      }
    }
  }

  if (mainState.metal.enabled) {
    metal();
  }

  if (mainState.theBlob.enabled) {
    theBlob();
  }

  if (mainState.pi.enabled) {
    pi();
  }

  if (mainState.skaters.enabled) {
    skaters();
  }

  if (mainState.tail.enabled) {
    //speed has direction
    //length is how often a tail
    if (mainState.tail.pspeed >= 0) {
      tailPos = ( ((mainState.patternStep * mainState.tail.pspeed) ) %  mainState.tail.plength);
    }
    else {
      tailPos = ( (((int)abs(65535 - mainState.patternStep) * (int)abs(mainState.tail.pspeed)) ) % mainState.tail.plength);
    }
    //    tailPos = ( ((mainState.patternStep * mainState.tail.pspeed) ) %  mainState.tail.plength);
    for (i = 0; i < num_leds; i++) {
      leds[i] = tailScale(leds[i] , abs(tailPos - (i %  mainState.tail.plength)));
    }
  }
  
  if (mainState.breathe.enabled) {
    //speed is tempo
    //length is depth of darkness
    nscale8_video(leds, NUM_LEDS, ( sin8((mainState.breathe.pspeed * mainState.patternStep / 6)))); //pspeed is approx bpm
  }

  if (mainState.sweep.enabled) {
    sweep();
  }

  if (mainState.poleChaser.enabled) {
    poleChaserOff();
  }


  // if (audienceSpot == 7) { //dim the guardian costume
  //   fade_video(leds, num_leds, 100);
  // }

  if (mainState.noiseFade.enabled) {
    #ifdef TWODEE
      noiseFade2D();
    #else
      noiseFade();
    #endif
  }

  if (mainState.theVoid.enabled) {
    theVoid();
  }

  // if (mainState.dimmer.enabled || true) {//dimmer
  // //  if (true) {
  //   fade_video(leds, num_leds, mainState.dimmer.plength * 25);
  // //    fade_video(leds, num_leds, 150);
  // }

  if (mainState.enlightenment.enabled) {
    enlightenmentBuildUp();
    //fade out more pixels progressively
    if (mainState.enlightenment.pspeed < 4) {
      for (int j = 0; j <= mainState.enlightenment.pspeed; j++) {
        uint8_t inc = primes[j];
        for (int i = 0; i < num_leds; i += inc) {
          uint8_t scale = 0;
          if (j == mainState.enlightenment.pspeed) {
            scale = 255 - mainState.enlightenment.decay;
          }
          leds[i].nscale8_video(scale);
        }
      }
    }
    if (mainState.enlightenment.pspeed == 4) {
      enlightenmentAchieved();
    }
  }

  if (mainState.nodeCount.enabled) {
    nodeCount();
  }

  if (mainState.rollCall.enabled) {
    rollCall();
  }

  if (mainState.rainbowZoom.enabled) {
    rainbowZoom();
  }

  if (mainState.launch.enabled) {
    launch();
  }

  if (mainState.powerSaver.enabled) {
    powerSaver();
  }

  // if (false) {
  //   paletteFill();
  // }

    alwaysOn();

  //  Serial.printf("%d - %d\n", frameCount, mainState.patternStep);

  //  if (mainState.patternStep >= NUM_LEDS) {//boo
  //    mainState.patternStep=0;
  //  }

  mainState.stale = false;
} // updatePatterns()

// Pattern functions, shared
CRGB tailScale (CRGB pixel, int pos) {
  switch (abs(pos)) {
    case 0:
      return (-pixel);
      break;
    case 2:
      return ( (pixel).nscale8(16) );
    default:
      return (pixel);
      break;
  }
}

void glitchPixel(uint16_t n){
  leds[n] = CRGB::Black;
}

void enlightenmentCallback(uint8_t enVal) {
  switch (enVal) {
    case 0:
      enlightenment.stopTimer();
      mainState.enlightenment.enabled = false;
      break;
    case 1:
      enlightenment.startTimer();
      mainState.enlightenment.enabled = true;
      break;
  }
}

void enlightenmentBuildUp() {
  float progress = (float) enlightenment.elapsed() / (float) enlightenTime;
  uint8_t attainment = 0; //Sotapanna - stream-enterer
  if (progress > 0.25) { //Sakadagami - once returner
    attainment = 1;
  }
  if (progress > 0.5) { //Anagami - non-returner
    attainment = 2;
  }
  if (progress > 0.75) { //Arahant - Deserving
    attainment = 3;
  }
  uint8_t decayVal = int(progress * 255 * 4) % 255;
  if (progress >= 1) {
    //enlightenment attained!
    decayVal = 255;
    attainment = 4;
  }
  decayVal = ease8InOutApprox(decayVal);
  mainState.enlightenment.decay = decayVal;
  if (mainState.enlightenment.pspeed != attainment) {
    mainState.enlightenment.pspeed = attainment;
  }

}

void enlightenmentAchieved() {
  enlightenment.stopTimer();
  mainState.enlightenment.enabled = false;
  fill_solid(outLeds, NUM_LEDS, CRGB::Black);
  FastLED.show();
  delay(3000);

  //lightning
  uint8_t frequency = 5;                                       // controls the interval between strikes
  uint8_t flashes = 8;                                          //the upper limit of flashes per strike
  unsigned int dimmer = 1;
  uint16_t ledstart;                                             // Starting location of a flash
  uint16_t ledlen; // Length of a flash

  for (int fl = 0; fl < 60; fl++) {
    ledstart = random16(num_leds);                               // Determine starting location of flash
    ledlen = random16(num_leds - ledstart);                      // Determine length of flash (not to go beyond NUM_LEDS-1)

    for (int flashCounter = 0; flashCounter < random8(3, flashes); flashCounter++) {
      if (flashCounter == 0) dimmer = 5;                        // the brightness of the leader is scaled down by a factor of 5
      else dimmer = random8(1, 3);                              // return strokes are brighter than the leader

      fill_solid(outLeds + ledstart, ledlen, CHSV(255, 0, 255 / dimmer));
//      for (int i=ledstart; i<ledstart+ledlen; i++){
//        outLeds[i] = CHSV(255, 0, 255 / dimmer);
//      }
      FastLED.show();                       // Show a section of LED's
      delay(random8(2, 15));                                    // each flash only lasts 4-10 milliseconds
      fill_solid(outLeds + ledstart, ledlen, CHSV(255, 0, 0));     // Clear the section of LED's
//      for (int i=ledstart; i<ledstart+ledlen; i++){
//        outLeds[i] = CHSV(255, 0, 0);
//      }
      FastLED.show();

      if (flashCounter == 0) delay (random8(10));                       // longer delay until next flash after the leader

      delay(random8(10));                                   // shorter delay between strokes
    } // for()

    delay(random8(frequency * 4));                            // delay between strikes
  }
  //fade back on in flashes
  for (int k = 1; k <= 1; k++) {
    uint8_t fadeOn = 0;
    uint16_t fadeBase = 0;
    while (fadeBase < 255) {
      fadeBase += k;
      fadeOn = ease8InOutApprox(fadeBase);
      fill_solid(outLeds, NUM_LEDS, CHSV(128, 180, fadeOn));
      FastLED.show();
      delay(6);
    }
    fill_solid(outLeds, NUM_LEDS, CHSV(128, 180, 255));
    FastLED.show();
    delay(k * 50);
  }
  delay(2000);
  mainState.glitter.enabled = true;
  mainState.glitter.plength = 200;
  mainState.glitter.pspeed = 16;
}

void ripple() {
  //  fadeToBlackBy(leds, NUM_LEDS, 20);                             // 8 bit, 1 = slow, 255 = fast
  static int rippleLoc;
  static uint8_t colour;                                               // Ripple colour is randomized.
  static int center = 0;                                               // Center of the current ripple.
  static int rippleStep = -1;                                          // -1 is the initializing step.
  static uint8_t myfade = 255;                                         // Starting brightness.
  switch (rippleStep) {
    case -1:                                                          // Initialize ripple variables.
      center = random(num_leds);
      colour = random8();
      rippleStep = 0;
      break;
    case 0:
      leds[center] = ColorFromPalette(currentPalette, colour, myfade, currentBlending);
      if (frameCount % stepRate == 0) {
        rippleStep ++;
      }
      break;
    case 108:                                                    // At the end of the ripples.
      if (random8(1,10)==5) {
        rippleStep = -1;
      }
      break;
    default:                                                          // Middle of the ripples.
      rippleLoc = ease8InOutApprox(rippleStep);
      leds[(center + rippleLoc + num_leds) % num_leds] += ColorFromPalette(currentPalette, colour, myfade / (rippleLoc + 1) * 2, currentBlending); // Simple wrap from Marc Miller
      leds[(center - rippleLoc + num_leds) % num_leds] += ColorFromPalette(currentPalette, colour, myfade / (rippleLoc + 1) * 2, currentBlending);
      
      if (frameCount % stepRate == 0) {
        rippleStep ++;// Next step.
      }
      break;
  } // switch step
} // ripple()

void blendwave() {
  static CRGB clr1;
  static CRGB clr2;
  static uint8_t blendSpeed;
  static uint16_t loc1;
  static uint8_t loc2;
  static uint8_t ran1;
  static uint8_t ran2;
  blendSpeed = beatsin8(6, 0, 255);
  clr1 = blend(CHSV(beatsin8(3, 0, 255), 255, 255), CHSV(beatsin8(4, 0, 255), 255, 255), blendSpeed); //TODO get colour from palette instead
  clr2 = blend(CHSV(beatsin8(4, 0, 255), 255, 255), CHSV(beatsin8(3, 0, 255), 255, 255), blendSpeed);
  loc1 = beatsin16(10, 0, num_leds - 1);
  fill_gradient_RGB(leds, 0, clr2, loc1, clr1);
  fill_gradient_RGB(leds, loc1, clr2, num_leds - 1, clr1);
} // blendwave()

void paletteBlendwave() {
  static CRGB clr1;
  static CRGB clr2;
  static uint8_t blendSpeed;
  static uint8_t loc1;
  static uint8_t loc2;
  static uint8_t ran1;
  static uint8_t ran2;
  //  blendSpeed = beatsin8(4, 0, 255);
  blendSpeed = sin8(4 * mainState.patternStep / 6);
  //  clr1 = blend(ColorFromPalette(currentPalette, beatsin8(2, 0, 255), 255), ColorFromPalette(currentPalette, beatsin8(3, 0, 255), 255), blendSpeed); 
  //  clr2 = blend(ColorFromPalette(currentPalette, beatsin8(3, 0, 255), 255), ColorFromPalette(currentPalette, beatsin8(2, 0, 255), 255), blendSpeed);
  clr1 = blend(ColorFromPalette(currentPalette, sin8(2 * mainState.patternStep / 6), 255), ColorFromPalette(currentPalette, sin8(3 * mainState.patternStep / 6), 255), blendSpeed); 
  clr2 = blend(ColorFromPalette(currentPalette, sin8(3 * mainState.patternStep / 6), 255), ColorFromPalette(currentPalette, sin8(2 * mainState.patternStep / 6), 255), blendSpeed);
  //  loc1 = beatsin8(6, 0, num_leds - 1);
  loc1 = map(sin8(6 * mainState.patternStep / 6), 0, 255, 0, num_leds-1);
  fill_gradient_RGB(leds, 0, clr2, loc1, clr1);
  fill_gradient_RGB(leds, loc1, clr2, num_leds - 1, clr1);
} // blendwave()

void holdingPattern() {
   uint8_t fps = 1000 / 20;
   uint8_t hPeriod = fps * 3; //every 3 seconds
   uint8_t hStep = mainState.patternStep % hPeriod;
   if (hStep == 0) {
     mainState.hue++;//use the hue as a palette index
   }
   for (int n = 0; n < nStrips; n++) {
     if (hStep < 11) {
       for (int j = stripLength - 3 - 11 + hStep; j < stripLength; j++) {
         int i = nX(n, j);
         leds[i] = ColorFromPalette(currentPalette, mainState.hue, 255);
       }
     }
     if ((hStep > 13 && hStep < 18) || (hStep > 20 && hStep < 27)) {
       for (int j = stripLength - 3; j < stripLength; j++) {
         int i = nX(n, j);
         leds[i] = ColorFromPalette(currentPalette, mainState.hue, 255);
       }
     }
   }
}

void alwaysOn() {
  if (mainState.patternStep % 144 == 0) {
    aoIndex++;
  }
  leds[aoIndex % num_leds] = ColorFromPalette(currentPalette, aoIndex % 256, 255);
}

void paletteFill() {
  for (int i = 0; i < num_leds; i++) {
    uint8_t pIdx = map(i, 0, num_leds - 1, 0, 255);
    leds[i] = ColorFromPalette(currentPalette, pIdx, 255);
  }
}

struct raindrop {
  uint16_t position = 0;
  uint8_t speed = 0;
};
raindrop drops[30*nStrips] = {};

void rain() {
  static uint16_t lastStep = mainState.patternStep;
  mainState.rain.plength = max((uint8_t) 3, mainState.rain.plength);
  //  fadeToBlackBy(leds, num_leds, 100);
  for (int strip = 0; strip < nStrips; strip++) {
    for (int nDrop = 0; nDrop < mainState.rain.plength; nDrop++) {
      int idx = nDrop + strip * mainState.rain.plength;
      if (drops[idx].speed == 0) {
        drops[idx].speed = random8(3, mainState.rain.pspeed);
      }
      if (drops[idx].position == 0) {
        drops[idx].position = max(1, stripLength - random8(1, 11));
      }
      if (mainState.patternStep != lastStep) {
        if (mainState.patternStep % drops[idx].speed == 0) {
          drops[idx].position--;
        }
      }
      //    uint8_t pos = ease8InOutApprox(dropPosition[nDrop]);
      //    uint8_t pos = map(dropPosition[nDrop], 0, 255, 0, stripLength-1);
      // uint16_t pos = dropPosition[nDrop];
      
        // int i = nX(strip, pos);
        leds[nX(strip, drops[idx].position)] += ColorFromPalette(currentPalette, (nDrop * 17) % 256, mainState.rain.decay);
      }
  }
  lastStep = mainState.patternStep;
}

void mapPattern() {
  for (int strip = 0; strip < nStrips; strip++) {
    for (int pos = stripLength - 1; pos >= 0; pos--) {
      int i = nX(strip, pos);
      leds[i] = ColorFromPalette(mapPalettes[mainState.mapPattern.plength - 1], (mainState.patternStep + i) * mainState.mapPattern.pspeed, 150);
    }
  }
}

void paletteDesignDisplay() {
  static uint8_t pos;
  pos = beatsin8(9, 0, stripLength);
  //  pos = (pos + stripLength/2) % stripLength;
  //  pos = pos % stripLength;
  leds[nX(0, pos)] = designColour;
  leds[nX(0, pos) + 1] = designColour;

  //current palette
  for (int ppos = 0; ppos < stripLength; ppos++) {
    uint8_t pIdx = map(ppos, 0, stripLength - 1, 0, 255);
    leds[nX(1, ppos)] = ColorFromPalette(currentDesignPalette, pIdx, 100);
  }

}

void sweep() {
// Creates a synchronized wave of light that travels across all nodes
// Each node lights up in sequence based on its sweepSpot 
// PARAMETERS:
//   mainState.sweep.decay (uint8_t): Fade duration in animation steps
//     - Each node fades 0→255→0 over this many steps
//     - Suggested range: 10-100
//
//   mainState.sweep.pspeed (uint8_t): Overlap control (1-255)
//     - 0   = All nodes light simultaneously (perfect sync)
//     - 128 = Nodes overlap 50% (next starts at previous peak)
//     - 255 = No overlap (next starts when previous finishes)
//
//   mainState.sweep.plength (uint8_t): Bit flags for visual modes
//     - Bit 0 (0x01): Palette mode - fill with color from currentPalette
//     - Bit 1 (0x02): Invert mode - sweep darkness instead of light
//     - Bit 2 (0x04): Harsh mode - binary on/off instead of smooth gradient
//
  static uint32_t sweepStart = 0;
  static bool resetFlag = true;
  static bool nodeActive = false;
  
  if (resetFlag) {
    sweepStart = mainState.patternStep + mainState.sweep.decay;
    resetFlag = false;
  }
  
  long elapsed = mainState.patternStep - sweepStart;
  uint16_t nodeGap = map(mainState.sweep.pspeed, 0, 255, 0, 2 * mainState.sweep.decay);
  long sweepDistance = abs(elapsed - (nodeGap * sweepSpot));
  
  // Track when node enters its fade window (prevents premature termination)
  if (!nodeActive && sweepDistance < mainState.sweep.decay) {
    nodeActive = true;
  }
  
  if (!nodeActive) {
    return;
  }
  
  uint8_t bright = map(sweepDistance, 0, mainState.sweep.decay, 255, 0);
  bright = ease8InOutApprox(bright);
  
  // Palette mode: fill LED strip with color based on sweepSpot position
  if (0x1 & mainState.sweep.plength) {
    fill_solid(leds, num_leds, ColorFromPalette(currentPalette, sweepSpot * 16));
  }
  
  // Harsh mode: binary on/off instead of smooth gradient
  if (mainState.sweep.plength & (0x1 << 2)) {
    if (sweepDistance < mainState.sweep.decay) {
      bright = 245;  // On
    } else {
      bright = 10;   // Off
    }
  }
  
  // Invert mode: sweep darkness instead of light
  if (mainState.sweep.plength & (0x1 << 1)) {
    bright = 255 - bright;
  }

  fade_video(leds, num_leds, bright);

  if (nodeActive && sweepDistance >= mainState.sweep.decay) {
    mainState.sweep.enabled = false;
    resetFlag = true;
    nodeActive = false;
  }
}

void skaters() {
  //  static uint8_t skaterPosition[num_leds/2] = {0};
  static uint8_t leaderPosition = 0;
  leaderPosition = (leaderPosition + mainState.skaters.pspeed) % stripLength;
  //  mainState.skaters.plength = min(mainState.skaters.plength, (int8_t) (9));
  for (int nSkater = 0; nSkater < mainState.skaters.plength; nSkater++) {
    uint8_t offset = sPrimes[8 - nSkater];
    for (int rep = 0; rep * offset < stripLength; rep++) {
      uint8_t pos = (leaderPosition + rep * offset) % stripLength;
      for (int strip = 0; strip < nStrips; strip++) {//eep triple nest for loop
        int i = nX(strip, pos);
  //          int i = 1;
        leds[i] = ColorFromPalette(cyclePalettes[(paletteCycleIndex + 5) % nPalettes], nSkater * 15, 255);
      }
    }
  }
}

void poleOff(int8_t n) { 
  leds[n*stripLength, (n+1)*stripLength - 1].fadeToBlackBy(255);
}

void poleChaserOff() {
  for (int pole=0; pole < nStrips; pole++) {
    if ((mainState.patternStep * mainState.poleChaser.pspeed) % nStrips == pole) {
      poleOff(pole);
    }
  }
}

void powerSaver() {
  if (mainState.powerSaver.plength>=5){
    return;
  }
  static int start = 0;
  fade_video(leds, num_leds, 100);
//  if (mainState.powerSaver.plength == 2) {
//    //turn off every 7th led 
//    for (int i=start; i<num_leds; i+=7) {
//      leds[i].nscale8(0);
//    }
//  }
  for (int j = 0; j <= mainState.powerSaver.plength; j++) {
        uint8_t inc = pPrimes[j];
        for (int i = 0; i < num_leds; i += inc) {
          leds[i].nscale8_video(0);
        }
      }
  if (mainState.patternStep % 244 == 0) {
    start = (start + 1) % 7;
  }
}

void ants() {
  static int leader = 0;
//  static int8_t pIdx = mainState.ants.decay;
  uint8_t nAnts = mainState.ants.plength;
  uint8_t spacing = mainState.ants.pspeed;
  int pos;
  for (int i=0; i<nAnts; i++) {
    uint8_t pIdx = map(i, 0, nAnts, 0, 255);
    pos = leader - (i * spacing);
    if ((pos >= 0) && (pos < stripLength)) {
      for (int strip = 0; strip < nStrips; strip++) {
        leds[nX(strip, pos)] = ColorFromPalette(currentPalette, pIdx, 150);
      }
    }
  }
  leader++;
  if (pos > stripLength) {
    leader = 0;
  }
}

void Fire2012(){
// Array of temperature readings at each simulation cell
  static byte heat[NUM_LEDS];

  // Step 1.  Cool down every cell a little
    for( int i = 0; i < NUM_LEDS; i++) {
      heat[i] = qsub8( heat[i],  random8(0, ((mainState.fire.decay * 10) / stripLength) + 2));
    }
  
    // Step 2.  Heat from each cell drifts 'up' and diffuses a little
    for (int s=0; s<nStrips; s++){
      for( int k= stripLength - 1; k >= 2; k--) {
//        byte coeff = heat[nX(s, k - 1)] + heat[nX(s, k - 2)] + heat[nX(s, k - 2)];
//        byte denom = 3;
        if (s == nStrips - 1) {
          heat[nX(s, k)] = (3 * (heat[nX(s, k - 1)] + heat[nX(s, k - 2)] + heat[nX(s, k - 2)]) + heat[nX(s - 1, k - 1)] + heat[nX(s - 1, k - 2)] + heat[nX(s - 1, k - 2)]) / 12;
        } else if (s == 0) {
          heat[nX(s, k)] = (3 * (heat[nX(s, k - 1)] + heat[nX(s, k - 2)] + heat[nX(s, k - 2)]) + heat[nX(s + 1, k - 1)] + heat[nX(s + 1, k - 2)] + heat[nX(s + 1, k - 2)]) / 12;
        } else {
          heat[nX(s, k)] = (5 * (heat[nX(s, k - 1)] + heat[nX(s, k - 2)] + heat[nX(s, k - 2)]) + heat[nX(s - 1, k - 1)] + heat[nX(s - 1, k - 2)] + heat[nX(s - 1, k - 2)]+ heat[nX(s + 1, k - 1)] + heat[nX(s + 1, k - 2)] + heat[nX(s + 1, k - 2)]) / 21;
        }
       
      }
    }
    
    // Step 3.  Randomly ignite new 'sparks' of heat near the bottom
    for (int s=0; s<nStrips; s++){
      if( random8() < mainState.fire.pspeed ) {
        int y = random8(int(stripLength/6));
        heat[nX(s, y)] = qadd8( heat[nX(s, y)], random8(160,255) );
      }
    }

    // Step 4.  Map from heat cells to LED colors
    for( int j = 0; j < NUM_LEDS; j++) {
      CRGB color = HeatColor( heat[j]);
      leds[j] = color;
    }
}

void launch() {
  
  static int sweepProgress = 0;
  static int sweepBase = 16;
  static int onFor = 72*6;
  static bool phase2 = false;
  static int phase2Progress = 0;
  static uint8_t lowCount = 0;
  uint8_t sweepRate = map(ease8InOutApprox(map(sweepBase, 0, 96, 0, 255)), 0, 255, 1, 96); //we want to use easing, which works on a scale of 0 to 255, but we are working on a scale of 3 to 96 instead.

  //stage 1 - fade out
  if (!phase2) {
    if (launchProgress <= 255/3) { // 255/3 = 85 frames (about 3 seconds)
      fadeToBlackBy(leds, num_leds, ease8InOutApprox(launchProgress*3));
    } else if (launchProgress < 85 + 25) { //stay black for 1 second
      fill_solid(leds, num_leds, CRGB::Black);
    } else if (launchProgress == 85 + 25) {
      fill_solid(leds, num_leds, CRGB::Black);
      patternsOff();
      mainState.paletteDisplay.enabled = false;
      controllerEnabled = false;
      fadeRate = 10;
      mainState.dimmer.plength = 1;
      sweepProgress = 0;
      targetPalette = CloudColors_p;
      if (sweepSpot == 99) {
        fadeRate = 150;
        mainState.breathe.enabled = true;
        mainState.breathe.pspeed = 30;
        mainState.ants.enabled = true;
        mainState.ants.plength = 62;
        mainState.ants.pspeed = 6;
      }
    } else if (sweepBase > 0) {
      if (sweepSpot != 99) {
        if ((sweepProgress >= sweepRate * sweepSpot) && (sweepProgress < (sweepRate * sweepSpot) + onFor)) {
          houseLights();
        }
      }
      sweepProgress++;
      if (sweepProgress == sweepRate * mainState.nodeCount.plength) {
        onFor = 3;
        fadeRate = min(fadeRate + 10, 255);
        sweepProgress = 0;
        lowCount++;
        mainState.ants.pspeed = sweepRate;
        if (sweepBase > 16) {
          sweepBase -= 4;
        } else if (sweepBase > 8) {
          sweepBase--;
        } else if ((sweepBase > 6) && (lowCount % 2 == 0)) {
          sweepBase--;
        } else if ((sweepBase > 4) && (lowCount % 4 == 0)) {
          sweepBase--;
        } else if ((sweepBase > 1) && (lowCount % 6 == 0)) {
          sweepBase--;
        } else if ((sweepBase == 1) && (lowCount % 12 == 0)) {
          sweepBase--;
        }
        if (sweepBase == 52) {
          mainState.tail.enabled = true;
          mainState.tail.plength = 255;
          mainState.tail.pspeed = 1;
        }
        if (sweepBase == 40) {
          mainState.tail.pspeed = 2;
        }
        if (sweepBase == 28) {
          mainState.tail.pspeed = 3;
        }
        if (sweepBase == 16) {
          mainState.tail.pspeed = 4;
        }
        Serial.printf("sweepBase: %d, sweepRate: %d\n", sweepBase, sweepRate);
      }
    } else {
      phase2 = true;
      houseLights();
      mainState.dimmer.plength = 0;
      fadeRate = 1;
      stepRate = 1;
      mainState.ants.enabled = true;
      mainState.ants.plength = 200;
      mainState.ants.pspeed = 6;  
      mainState.ants.decay = 150;
    }
  }

  if (phase2) {
    //5 seconds of house lights
    if (phase2Progress < 175) {
      houseLights();
    } else if ((phase2Progress % 2 == 0) && (fadeRate < 255)) {
      fadeRate++;
    } else if (phase2Progress < 1023) {
      if (phase2Progress % 75 == 0) {
        mainState.ants.pspeed += 4;
      }
    } else if (phase2Progress == 1023) {
      mainState.launch.enabled = false;
      tranquilityMode();
      mainState.ants.enabled = true;
      mainState.glitter.enabled = true;
      mainState.glitter.pspeed = 1;
      mainState.glitter.plength = 255;
      fadeRate = 10;
      controllerEnabled = true;
      phase2 = false;
      launchProgress = 0;
      sweepProgress = 0;
      sweepBase = 64;
      onFor = 72*6;
      phase2Progress = 0;
    }
    phase2Progress++;
  }

  launchProgress++;
}

void houseLights() {
    fill_solid(leds, num_leds, CRGB::White);
    for (int i=0; i+1<num_leds; i+=3) {
        leds[i] = CRGB::Black;
        leds[i+1] = CRGB::Black;
    }
    fadeToBlackBy(leds, NUM_LEDS, 128);
}

void rainbow() {
    for (int i=0; i<NUM_LEDS; i++) {
      leds[i] = ColorFromPalette(RainbowColors_p, mainState.patternStep * mainState.rainbow.pspeed + i * mainState.rainbow.plength, mainState.rainbow.decay);
    }
}

void rainbowZoom() {
  //length is how many times the leds span more than 12
  // ie length=1 means the patterns spans 12 indices,length=255 means the span is 12*255.
  // speed is how fast it scrolls
  //decay is centre index
  uint8_t bri = 255;
  if (paletteCycleIndex == 2){
    bri = 20;
  }
  // for (int i=0; i<NUM_LEDS; i++) {
  //   uint16_t pal_idx = map(i, 0, num_leds-1, 0, mainState.rainbowZoom.plength * 12);
  //   uint8_t hue = (pal_idx + mainState.rainbowZoom.decay) % 256;
  //   // uint16_t led_idx = (i + mainState.patternStep * mainState.rainbowZoom.pspeed) % num_leds;
  //   //instead of that, let's just center the pattern at the middle of leds
  //   uint16_t led_idx = (i + num_leds / 2) % num_leds;
  //   leds[led_idx] = ColorFromPalette(RainbowColors_p, hue, brightness);
  // }

  // let's try another way

  for (int i=0; i<num_leds/2; i++) {
    uint16_t pal_distance = map(i, 0, (num_leds/2)-1, 0, mainState.rainbowZoom.plength * 6);
    if (i + (num_leds / 2) <= num_leds){
      uint8_t huePlus = (uint8_t)(mainState.rainbowZoom.decay + pal_distance);
      uint16_t led_idx = i + (num_leds / 2);
      leds[led_idx] = ColorFromPalette(RainbowColors_p, huePlus, bri);
    }
    if ((num_leds / 2) - i >= 0) {
      uint8_t hueMinus = (uint8_t)(mainState.rainbowZoom.decay - pal_distance);
      uint16_t led_idx = (num_leds / 2) - i;
      leds[led_idx] = ColorFromPalette(RainbowColors_p, hueMinus, bri);
    }
  }

  // update values
  uint8_t progress;
  if (zoomTimer.remaining() < 2000) {
    progress = 1;
  } else {
    progress = max(1, (int)map(zoomTimer.elapsed(), 0, ZOOM_INTERVAL - 2000, 240, 1));
  }
  mainState.rainbowZoom.plength = progress;
  if (zoomTimer.isItTime()){
    mainState.rainbowZoom.enabled = false;
  }
}

void noisePattern() {
  for (int i=0; i<num_leds; i++) {
//    uint8_t val = (3*inoise8(i*mainState.noise.plength, mainState.patternStep * mainState.noise.pspeed)%256);
    uint8_t val = inoise8(i*mainState.noise.plength, mainState.patternStep * mainState.noise.pspeed);
    int vm = map(val, 0, 255, -80, 255+80);
    uint8_t pv = (uint8_t)min(255, max(vm, 0));
    leds[i] = ColorFromPalette(currentPalette, pv, 255);
//    Serial.println(val);
//    uint8_t bri = (val + 0) % 256;
//    bri = max(0, bri - 130);
//    bri = map(bri, 0, 256-130, 0, 255);
////    bri = map(bri, 0, 255, 0, 10);
////    bri = map(bri, 0, 10, 0, 120);
//    bri = dim8_video(bri);
//    if (bri > 0) {
//      leds[i] = ColorFromPalette(currentPalette, val, bri);
//    }
  }
}

void noise2DPattern() {
  for (int i=0; i<nStrips; i++) {
    for (int j=0; j<stripLength; j++) {
      uint8_t val = inoise8(i*stripSpacing*mainState.noise.plength, j*mainState.noise.plength, mainState.patternStep * mainState.noise.pspeed);

      int vm = map(val, 0, 255, -80, 255+80);
      uint8_t pv = (uint8_t)min(255, max(vm, 0));
      leds[nX(i, j)] = ColorFromPalette(currentPalette, pv, 255);
    }

  }
}

void noiseFade() {
  for (int i=0; i<num_leds; i++) {
  //    uint8_t val = (uint8_t) max((int8_t) 0, (int8_t) (1.2*inoise8(i*mainState.noiseFade.plength*2, mainState.patternStep * mainState.noiseFade.pspeed)-20));
    uint8_t val = inoise8(i*mainState.noiseFade.plength, mainState.patternStep * mainState.noiseFade.pspeed);
    int vm = map(val, 0, 255, -190, 300);
    uint8_t pv = (uint8_t)min(255, max(vm, 0));
    if (pv < 245){
      leds[i] %= pv;
    }
  }
}

void noiseFade2D() {
  for (int i=0; i<nStrips; i++) {
    for (int j=0; j<stripLength; j++) {
  //    uint8_t val = (uint8_t) max((int8_t) 0, (int8_t) (1.2*inoise8(i*mainState.noiseFade.plength*2, mainState.patternStep * mainState.noiseFade.pspeed)-20));
      uint8_t val = inoise8(i*stripSpacing*mainState.noiseFade.plength, j*mainState.noise.plength, mainState.patternStep * mainState.noiseFade.pspeed);
      int vm = map(val, 0, 255, -190, 300);
      uint8_t pv = (uint8_t)min(255, max(vm, 0));
      if (pv < 245){
        leds[nX(i, j)] %= pv;
      }
    }
  }
}

void air() {
  for (int i=0; i<num_leds; i++) {
  //    uint8_t val = (uint8_t) max((int8_t) 0, (int8_t) (1.2*inoise8(i*mainState.noiseFade.plength*2, mainState.patternStep * mainState.noiseFade.pspeed)-20));
    uint8_t val = inoise8(i*mainState.air.plength*2, mainState.patternStep * mainState.air.pspeed);
    if (val > 100 && val < 120){
      val = map(val, 100, 120, 10, 240);
      leds[i] = ColorFromPalette(currentPalette, val, 250);
    }
  }
}

void metal(){  
//  leds[10] = CHSV(120, 180, 255);
  for (int i=0; i<mainState.metal.pspeed; i++){
//    leds[i] = ColorFromPalette(currentPalette, random8(), 250);
    if (random8() < mainState.metal.plength) {
      uint16_t r = random16(num_leds);
      leds[nX(random8(nStrips), random8((uint8_t)stripLength))] = ColorFromPalette(currentPalette, random8(), 250);
    }
  }
}

void theVoid() {
  // Clamp total affected length to 2/3 of strip (spreads in both directions)
  // Total affected: 2 * (plength + decay)
  uint16_t totalAffected = 2 * (mainState.theVoid.plength + mainState.theVoid.decay);
  uint16_t maxAffected = (num_leds * 2) / 3;
  
  if (totalAffected > maxAffected) {
    // Scale both plength and decay proportionally
    float scale = (float)maxAffected / (float)totalAffected;
    mainState.theVoid.plength = (uint8_t)(mainState.theVoid.plength * scale);
    mainState.theVoid.decay = (uint8_t)(mainState.theVoid.decay * scale);
  }
  
  uint16_t pos = inoise16(mainState.patternStep * mainState.theVoid.pspeed * 100);
  pos = map(pos, 0, 65535, 0, 3*num_leds);
  pos = pos % num_leds;
  //  uint16_t pos = inoise16((uint32_t)mainState.patternStep*1000);
  //  uint16_t t = inoise16((uint32_t)mainState.patternStep);
  //  uint16_t tt = inoise16(1, 1, (uint32_t)mainState.patternStep);
  //  uint16_t n1 = inoise16;
  //  pos = pos % num_leds;
  //  Serial.println(mainState.patternStep);
  //  Serial.println(t);
  //  
  //  Serial.println(tt);
  //  Serial.println(pos);
  //  Serial.println();
  //  Serial.print("patternStep:");
  //  Serial.print(mainState.patternStep);
  //  Serial.print(",");
  //  Serial.print("Pos:");
  //  Serial.println(pos);
  for (int i=0; i<mainState.theVoid.plength + mainState.theVoid.decay; i++){
    if (i < mainState.theVoid.plength){
      leds[(pos + i + num_leds) % num_leds].fadeToBlackBy(255);
      leds[(pos - i + num_leds) % num_leds].fadeToBlackBy(255);
    } else {
      leds[(pos + i + num_leds) % num_leds].fadeLightBy(map(i - mainState.theVoid.plength, 0, mainState.theVoid.decay, 255, 0));
      leds[(pos - i + num_leds) % num_leds].fadeLightBy(map(i - mainState.theVoid.plength, 0, mainState.theVoid.decay, 255, 0));
    }
  }
}

void theBlob() {
  // Clamp total affected length to 2/3 of strip (spreads in both directions)
  // Total affected: 2 * (plength + decay)
  uint16_t totalAffected = 2 * (mainState.theBlob.plength + mainState.theBlob.decay);
  uint16_t maxAffected = (num_leds * 2) / 3;
  
  if (totalAffected > maxAffected) {
    // Scale both plength and decay proportionally
    float scale = (float)maxAffected / (float)totalAffected;
    mainState.theBlob.plength = (uint8_t)(mainState.theBlob.plength * scale);
    mainState.theBlob.decay = (uint8_t)(mainState.theBlob.decay * scale);
  }
  
  uint16_t pos = inoise16(mainState.patternStep * mainState.theBlob.pspeed * 100);
  pos = map(pos, 0, 65535, 0, 3*num_leds);
  pos = pos % num_leds;
  for (int i=0; i<mainState.theBlob.plength + mainState.theBlob.decay; i++){
    uint8_t val = inoise8(i*mainState.noise.plength, mainState.patternStep * mainState.noise.pspeed);
    int vm = map(val, 0, 255, -80, 255+80);
    uint8_t pv = (uint8_t)min(255, max(vm, 0));
    uint8_t bri = map(i - mainState.theBlob.plength, 0, mainState.theBlob.decay, 255, 0);
    bri = max((uint8_t)0, (uint8_t)min((uint8_t)255, bri));
    leds[(pos + i + num_leds) % num_leds] += ColorFromPalette(currentPalette, pv, bri);
    leds[(pos - i + num_leds) % num_leds] += ColorFromPalette(currentPalette, pv, bri);
  }
}

void pi() {
  static int count = 0;
  int gap = 2;
//  if (count > stripLength * 5){
//    fadeToBlackBy(leds, NUM_LEDS, 255);
//    count = 0;
//  }
  int n = map(random8(), 0, 255, 0, num_leds);
  int strip = n / stripLength;
  float y = strip * stripSpacing;
  float x = n % stripLength;
  if (x >= stripLength - gap) {
    y += 0.5 + ((int) x % (stripLength - gap));
  }
  x = min(x, float(stripLength - gap));
  if (stripDirection[strip] == -1){
    x = stripLength - gap - x;
  }
  float dist = sqrt(pow((float) x, 2) + pow((float) y, 2));
  CRGB col = ColorFromPalette(currentPalette, mainState.pi.decay, 255);
  if (dist > (stripLength - gap)){
    col = -col;
  }
  leds[n] = col;
  count++;

}

void nodeCount(){
  setStepRate(1);
  //pulseTime is mainState.nodeCount.decay * 10
  //nodeCount is mainState.nodeCount.plength
  //nodeCountTimer will be set to pulseTime * nodeCount
  uint8_t pulseWidth = mainState.nodeCount.pspeed;
  uint32_t pulseTime = mainState.nodeCount.decay * 10;
  uint8_t pulseProgress = map(nodeCountTimer.elapsed() % pulseTime, 0, pulseTime, 0, 255);
  pulseProgress = ease8InOutCubic(pulseProgress);
  // the pulse space maps onto a length of stripLength - 1 + pulseWidth
  // let's work out how much of that space the pulse takes up
  uint8_t pulseWidthMapped = map(pulseWidth, 0, num_leds - 1 + pulseWidth, 0, 255);
  fill_solid(leds, num_leds, CRGB::Black);
  // fadeToBlackBy(leds, num_leds, 50);
  for (uint8_t i=0; i<num_leds; i++){
    uint8_t pos = map(i, 0, num_leds - 1, pulseWidthMapped, 255 - pulseWidthMapped);
    uint8_t distance = abs((int)pos - (int)pulseProgress);
    uint8_t brightness;
    uint8_t colourIndex = map(i, 0, num_leds - 1, 0, 255);
    if (distance < pulseWidthMapped/2){
      brightness = 255;
    } else if (distance > pulseWidthMapped){
      // leds[i].fadeLightBy(50);
      continue;
    } else {
      brightness = map(distance, pulseWidthMapped/2, pulseWidthMapped, 255, 0);
    }
    brightness = ease8InOutCubic(brightness);

      leds[i] = ColorFromPalette(currentPalette, colourIndex, brightness);
  }
  if (nodeCountTimer.isItTime()){
    mainState.nodeCount.enabled = false;
    setStepRate(oldStepRate);
    // Serial.println("Node count finished");
  }
}

void rollCall() {
  //4 frames up
  //10 frames down
  //6 frames off
  // = 1 beat (20 frames)
  //sweepSpot + 1 times
  // then 2 beats off
  // repeat 4 times
  
  // create references to the variables to make the life easier
  int8_t& frameInBeat = mainState.rollCall.pspeed;
  uint8_t& currentBeat = mainState.rollCall.plength;
  uint8_t& currentCycle = mainState.rollCall.decay;
  uint8_t n = sweepSpot + 1;

  uint8_t bri = 0;
  if (currentBeat < n){
    if (frameInBeat < 4) {
      bri = map(frameInBeat, 0, 3, 0, 255);
      bri = ease8InOutApprox(bri);
    } else if (frameInBeat < 14) {
      bri = map(frameInBeat, 4, 13, 255, 0);
      bri = ease8InOutApprox(bri);
    }
  }
  for (int i=0; i<num_leds; i++) {
    leds[i] = ColorFromPalette(currentPalette, map(i, 0, num_leds - 1, 0, 255), bri);
  }

  frameInBeat++;
  if (frameInBeat >= 19) {
    //reset beat
    frameInBeat = 0;
    currentBeat++;
    if (currentBeat > n + 2) {
      //reset cycle
      currentBeat = 0;
      currentCycle++;
      if (currentCycle > 3) {
        currentCycle = 0;
        mainState.rollCall.enabled = false;
        setStepRate(oldStepRate);
      }
    }
  }


}

uint16_t nX(uint8_t n, int x) {
  uint16_t i;
  n = min(n, nStrips);
  x = min(x, stripLength - 1);

  if ( stripDirection[n] == 1 ) {
    i = (n) * stripLength + x;
  } else {
    i = (n) * stripLength + stripLength - x - 1;
  }
  return min(i, num_leds);
}

void dontGetBored(){
  
  if (boredTimer.isItTime()) {
    Serial.println("Bored!");
    boredTimer.resetTimer();
    if (!mainState.launch.enabled){
      uint8_t ran = random8();
        if (ran < 5) {
          mainState.launch.enabled = true;
          Serial.println("launch");
        } else if (ran < 25) {
          noiseTest();
          noiseFader();
          Serial.println("noise test noise fader");
        } else if (ran < 40) {
          earthMode();
          Serial.println("earth");
        } else if (ran < 60) {
          fireMode();
          Serial.println("fire");
        } else if (ran < 80) {
          airMode();
          Serial.println("air");
        } else if (ran < 100) {
          rainbowSpiral();
          Serial.println("spiral");
        } else if (ran < 120) {
          metalMode();
          Serial.println("metal");
        } else if (ran < 140) {
          tripperTrapMode();
          Serial.println("tripperTrap");
        } else if (ran < 160) {
          antsMode();
          Serial.println("Ants!");
        } else if (ran < 180) {
          doubleRainbow();
          Serial.println("rainbow");
        } else if (ran < 200) {
          blender();
          Serial.println("blender");
        } else if (ran < 220) {
          tranquilityMode();
          Serial.println("tranquility");
        } else {
          upset_mainState();
          Serial.println("random");
        }
    }
  }
}

void setSweepFromDuration(int duration) {
  // Calculate decay so sweep takes the same time as swipe duration
  // 
  // Each animation step takes: frameTimer.interval / stepRate milliseconds
  // With pspeed=84, nodeGap = 168*decay/255 ≈ 0.659*decay
  // Total sweep duration in steps = nodeGap*(nodeCount-1) + decay
  //                                = decay * ((168*nodeCount + 87) / 255)
  // Total time (ms) = steps * (frameTimer.interval / stepRate)
  // 
  // Solving for decay:
  // decay = duration * 255 * stepRate / (frameTimer.interval * (168*nodeCount + 87))
  
  mainState.sweep.pspeed = 84; // About 25% overlap between nodes
  
  uint8_t nodeCount = mainState.nodeCount.plength;
  uint32_t frameInterval = frameTimer.getInterval(); // should be 22ms
  
  // Calculate decay to match swipe duration
  uint32_t decayCalc = (uint32_t)duration * 255 * stepRate / (frameInterval * (168 * nodeCount + 87));
  mainState.sweep.decay = constrain(decayCalc, 10, 255);
  
  if (debugging){
    Serial.printf("Sweep: plength=%d, duration=%dms, nodeCount=%d, stepRate=%d, frameInterval=%d\n", 
                  mainState.sweep.plength, duration, nodeCount, stepRate, frameInterval);
    Serial.printf("  Calculated decay=%d (raw=%lu), pspeed=%d\n", 
                  mainState.sweep.decay, decayCalc, mainState.sweep.pspeed);
  }
}

void processWSMessage(){
  if (!controllerEnabled){
    return;
  }
  DeserializationError error;
  error = deserializeJson(wsMsg, wsMsgString);
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    Serial.println(wsMsgString);
    return;
  }
  if (debugging){
    Serial.print("Processing JSON message: ");
  }

  uint8_t mtype = wsMsg["msgType"].as<int>();
    //  Serial.println("that json again is:");
    //  serializeJson(wsMsg, Serial);

  JsonArray paletteArrayTmp;
  
  uint8_t paletteArray[48] = {};
  uint8_t bleep;
  pattern *pat;
  bool *lock;
  if (mtype) {
    if (debugging) {
      Serial.printf(" of msgType %i\n", mtype);
    }
    boredTimer.resetTimer();
   switch (mtype) {
     case 1:
       upset_mainState();
       break;
     case 2:
       doubleRainbow();
       break;
     case 3:
       tranquilityMode();
       break;
     case 4:
      //  nextPalette();
      next_mg_palette();
       break;
     case 5:
       tripperTrapMode();
       break;
     case 6:
       antsMode();
       break;
     case 7:
       shootingStars();
       break;
     case 8:
       mainState.houseLights.enabled = !mainState.houseLights.enabled;
       break;
     case 9:
       setStepRate(1);
       mainState.launch.enabled = true;
       break;
     case 10:
       setStepRate(wsMsg["val"].as<int>());
       break;
     case 11:
       setFadeRate(wsMsg["val"].as<int>());
       break;
     case 12:
      //  mainState.dimmer.plength = wsMsg["val"].as<int>();
      //  mainState.dimmer.plength = min((uint8_t)10, mainState.dimmer.plength);
        FastLED.setBrightness(wsMsg["val"].as<int>());
       break;
     case 13:
       setNRipples(wsMsg["val"].as<int>());
       break;
     case 14:
       noiseTest();
       break;
     case 15:
       noiseFader();
       break;
     case 16:
       mainState.noise.plength = wsMsg["val"].as<int>();
       break;
     case 17:
       mainState.noise.pspeed = wsMsg["val"].as<int>();
       break;
     case 18:
       mainState.noiseFade.plength = wsMsg["val"].as<int>();
       break;
     case 19:
       mainState.noiseFade.pspeed = wsMsg["val"].as<int>();
       break;
     case 20:
       earthMode();
       break;
     case 21:
       fireMode();
       break;
     case 22:
       airMode();
       break;
     case 23:
       waterMode();
       break;
     case 24:
       metalMode();
       break;
     case 25:
       mainState.air.plength = wsMsg["val"].as<int>();
       break;
     case 26:
       mainState.air.pspeed = wsMsg["val"].as<int>();
       break;
     case 28:
       rippleGeddon();
       break;
     case 29:
       tailTime();
       break;
     case 30:
        //rainbowNoise
        setPalette(9);
        noiseTest();
        noiseFader();
        break;
     case 31:
       flashGrid();
       break;
     case 32:
       mainState.fire.decay = wsMsg["val"].as<int>();
       break;
     case 33:
       mainState.fire.pspeed = wsMsg["val"].as<int>();
       break;
      case 34:
        setPalette(wsMsg["val"].as<int>());
        break;
      case 35:
        paletteArrayTmp = wsMsg["palette"].as<JsonArray>();
        copyArray(paletteArrayTmp, paletteArray);
        for (int i = 0; i < 16; i++) {
          int j = i * 3;
          targetPalette[i] = CRGB(paletteArray[j], paletteArray[j + 1], paletteArray[j + 2]);
        }
        break;
      case 36:
        pat = patternPointers[wsMsg["pointer"].as<int>()];
        if (wsMsg["param"].as<int>() == 0){
          // Serial.println("speed");
          pat->pspeed = wsMsg["val"].as<int>();
        } else if (wsMsg["param"].as<int>() == 1){
          // Serial.println("length");
          pat->plength = wsMsg["val"].as<int>();
        } else {
          // Serial.println("decay");
          pat->decay = wsMsg["val"].as<int>();
          // Serial.println(pat->decay);
        }
        if (mainState.powerSaver.plength == 6){
          holdingPatternMode(1);
        }
        break;
      case 37:
        pat = patternPointers[wsMsg["pointer"].as<int>()];
        patternsOff();
        pat->enabled = true;
        break;
      case 38:
        pat = patternPointers[wsMsg["pointer"].as<int>()];
        pat->enabled = wsMsg["enabled"].as<bool>();
        // Serial.println(mainState.ants.enabled);
        break;
      case 39:
        rainbowSpiral();
        break;
      case 40:
       blender();
       break;
      case 41:
        enlightenmentCallback(wsMsg["val"].as<int>());
        break;
      case 42:
        if (wsMsg["magnitude"].as<int>() == 0) {
          mainState.skaters.enabled = false;
        } else {
          mainState.skaters.enabled = true;
          mainState.skaters.plength = abs(wsMsg["magnitude"].as<int>());
          mainState.skaters.pspeed = 1;
          if (wsMsg["direction"].as<int>() == 1){
              for (int i=0; i<nStrips; i++) {
                stripDirection[i] = (wsMsg["magnitude"].as<int>() / abs(wsMsg["magnitude"].as<int>())) * directionLR[i];
              }
          } else {
              for (int i=0; i<nStrips; i++) {
                stripDirection[i] = (wsMsg["magnitude"].as<int>() / abs(wsMsg["magnitude"].as<int>())) * directionUD[i];
              }
          }
        }
        break;
      case 43:
        if (!(wsMsg["enabled"].as<bool>())){
          upset_mainState();
        } else if (wsMsg["primed"].as<bool>()){
          mainState.launch.enabled = true;
        } else {
          tripperTrapMode();
        }
        break;
      case 44:
        for (JsonObject lock_i : wsMsg["locks"].as<JsonArray>()) {
            lock = locks[lock_i["lockNumber"].as<int>()];
            *lock = !lock_i["lockState"].as<bool>();
        }

        // lock = locks[wsMsg["lockNumber"].as<int>()];
        // *lock = !wsMsg["enabled"].as<bool>();
        // Serial.println(stepRateLocked);
        // Serial.println(fadeRateLocked);
        // Serial.println(brightnessLocked);
        // Serial.println(paletteLocked);
        break;
      case 48:
        mainState.sweep.enabled = true;
        mainState.sweep.plength = wsMsg["val"].as<int>();
        break;
      case 50:
        #ifdef NUMBER
        if (NUMBER != wsMsg["val"].as<int>()){
        #endif
          zoomToColour(wsMsg["val"].as<int>());
        #ifdef NUMBER
        }
        #endif
        break;
      case 51:
        mg_noise_party();
        break;
      case 52:
        mg_blob();
        break;
      case 53:  
        mg_random();
        break;
      case 54:  
        enlightenmentAchieved();
        break;
      case 55:  
        returnTimer.startTimer();
        break;
      case 56:
        chillPill();
        break;
      case 60:
        // Sweep with swipe duration
        mainState.sweep.plength = wsMsg["plength"].as<int>();
        setSweepFromDuration(wsMsg["duration"].as<int>());
        mainState.sweep.enabled = true;
        break;
      case 63:
        nodeCounter();
        break;
      case 127:
        rollCaller();
        break;
   }
  }
}
