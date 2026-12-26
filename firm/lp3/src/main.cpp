/*
    I am trying my best alright dont judge this is my first time doing cpp and i just need something
   that wont explode and plays one rand song once pressed
   written by Rosikur on the 26th of December
   at 1:30 AM Merry Christmas and join Hackclub ^^

*/
/* Download these in Ardoiuno or pio:
 * - Arduino
 * - ESP8266 Audio
 * - Wire (shall be included in Arduino)
 * - U8g2lib
 */

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <vector>
#include <algorithm>
#include <AudioGeneratorMP3.h>
#include <AudioGeneratorFLAC.h>
#include <AudioGeneratorAAC.h>
#include <AudioGeneratorOpus.h>
#include <AudioFileSourceSD.h>
#include <AudioOutputI2S.h>
#include <Wire.h>
#include <U8g2lib.h>

// pictures for the disc (from Lopaka)
static const unsigned char image_paint_4_bits[] U8X8_PROGMEM = {0x7f, 0x7f, 0x7f};
static const unsigned char image_paint_5_bits[] U8X8_PROGMEM = {0x1e, 0x3f, 0x3f, 0x3f,
                                                                0x3f, 0x3f, 0x3f};

// I2S (DAC)
const int I2S_BCK = 0;
const int I2S_LRCK = 1;
const int I2S_DIN = 3;

// SD card (SPI)
const int SD_CLK = 4;
const int SD_MISO = 5;
const int SD_MOSI = 6;
const int SD_CS = 7;

// OLED (I2C)
const int OLED_SDA = 8;
const int OLED_SCL = 9;

const int BUTTONS = 2; // all 5 buttons
const int AMP_EN = 20;

const float MAX_GAIN = 0.7; // real loudness limit (screen shows this as 100)
int volume = 30;            // what you see: 0 - 100
bool paused = false;

AudioGenerator* decoder = nullptr;
AudioOutputI2S* out = nullptr;
AudioFileSourceSD* source = nullptr;
std::vector<String> songs;
int current = 0;
unsigned long volumeShownAt = 0; // 0 = volume screen not showing

U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);

// ---------- screens ----------

// "/My Song.mp3" -> "My Song"
String songTitle()
{
    String name = songs[current].substring(1);
    return name.substring(0, name.lastIndexOf('.'));
}

void showNowPlaying()
{
    u8g2.clearBuffer(); // start with an empty screen
    u8g2.setFontMode(1);
    u8g2.setBitmapMode(1);
    u8g2.setFont(u8g2_font_6x10_tf); // "tf" includes ä ö ü
    u8g2.drawStr(8, 13, "Now Playing:");
    u8g2.drawEllipse(112, 15, 11, 11);
    u8g2.drawEllipse(112, 15, 4, 4);
    u8g2.drawXBMP(109, 14, 7, 3, image_paint_4_bits);
    u8g2.drawXBMP(110, 12, 6, 7, image_paint_5_bits);

    u8g2.setClipWindow(0, 0, 99, 32); // keep long titles off the disc
    u8g2.drawUTF8(8, 25, songTitle().c_str());
    u8g2.setMaxClipWindow();

    u8g2.sendBuffer(); // show it
}

void showPaused()
{
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawStr(8, 13, "Paused");

    u8g2.setClipWindow(0, 0, 103, 32); // keep long titles off the pause icon
    u8g2.drawUTF8(8, 25, songTitle().c_str());
    u8g2.setMaxClipWindow();

    u8g2.drawBox(107, 6, 3, 19); // left pause bar
    u8g2.drawBox(115, 6, 3, 19); // right pause bar
    u8g2.sendBuffer();
}

// picks the right screen
void showScreen()
{
    if (songs.empty())
        return;
    if (paused)
        showPaused();
    else
        showNowPlaying();
}

void showVolume()
{
    int barWidth = volume * 116 / 100; // 100 = full bar

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.drawStr(8, 13, "Volume");
    u8g2.drawStr(100, 13, String(volume).c_str()); // the number
    u8g2.drawFrame(7, 21, 116, 6);
    if (barWidth >= 4) // rounded box can't be drawn thinner
        u8g2.drawRBox(7, 22, barWidth, 4, 1);
    u8g2.sendBuffer();

    volumeShownAt = millis(); // remember when we showed it
}

// ---------- buttons and music ----------

int readButton()
{
    int mv = analogReadMilliVolts(BUTTONS);
    if (mv < 300)
        return 1;
    if (mv < 825)
        return 2;
    if (mv < 1350)
        return 3;
    if (mv < 1960)
        return 4;
    if (mv < 2800)
        return 5;
    return 0;
}

AudioGenerator* makeDecoder(String path)
{
    path.toLowerCase();
    if (path.endsWith(".mp3"))
        return new AudioGeneratorMP3();
    if (path.endsWith(".flac"))
        return new AudioGeneratorFLAC();
    if (path.endsWith(".aac"))
        return new AudioGeneratorAAC();
    if (path.endsWith(".opus"))
        return new AudioGeneratorOpus();
    return nullptr; // unknown type
}

void scanSongs()
{
    File root = SD.open("/");
    while (File f = root.openNextFile())
    {
        String name = f.name();
        String lower = name;
        lower.toLowerCase();
        if (!f.isDirectory() && !name.startsWith(".") &&
            (lower.endsWith(".mp3") || lower.endsWith(".flac") || lower.endsWith(".aac") ||
             lower.endsWith(".opus")))
        {
            songs.push_back("/" + name);
        }
    }
}

void shuffleSongs()
{
    for (int i = (int)songs.size() - 1; i > 0; i--)
    {
        std::swap(songs[i], songs[esp_random() % (i + 1)]);
    }
}

void playSong(int i)
{
    if (i < 0 || i >= (int)songs.size())
        return;
    if (decoder)
    {
        decoder->stop();
        delete decoder;
        decoder = nullptr;
    }
    delete source;
    source = new AudioFileSourceSD(songs[i].c_str());
    decoder = makeDecoder(songs[i]);
    current = i;
    paused = false;
    if (decoder && decoder->begin(source, out))
    {
        digitalWrite(AMP_EN, HIGH); // playing: amp on
    }
    else
    {
        digitalWrite(AMP_EN, LOW); // failed: amp off
        Serial.println("Can't play it");
    }
    showScreen();
}

// turns 0 - 100 into the real loudness 0.0 - 0.7
void setVolume()
{
    out->SetGain(volume / 100.0 * MAX_GAIN);
}

// Button cross on the PCB (the number is what readButton() returns):
//              1 = up (SW1): louder
// 3 = left (SW3): previous   2 = middle (SW2): play/pause   5 = right (SW5): next
//              4 = down (SW4): quieter
void handleButtons()
{
    static int lastRead = 0, pressed = 0;
    static unsigned long changedAt = 0;

    int b = readButton();
    if (b != lastRead)
    {
        lastRead = b;
        changedAt = millis();
    }
    if (millis() - changedAt < 30 || b == pressed)
        return;
    pressed = b;

    int n = songs.size();
    if (n == 0 || b == 0)
        return;

    if (b == 2) // middle
    {
        paused = !paused;
        digitalWrite(AMP_EN, paused ? LOW : HIGH);
        showScreen();
    }
    if (b == 5 && !paused) // next, only while playing
        playSong((current + 1) % n);
    if (b == 3 && !paused) // previous, only while playing
        playSong((current + n - 1) % n);
    if (b == 1 || b == 4) // up or down
    {
        volume = constrain(volume + (b == 1 ? 5 : -5), 0, 100);
        setVolume();
        showVolume();
    }
}

void setup()
{
    pinMode(AMP_EN, OUTPUT);
    digitalWrite(AMP_EN, LOW);
    Serial.begin(115200);
    delay(2000); // time for the USB monitor to connect
    u8g2.begin();
    SPI.begin(SD_CLK, SD_MISO, SD_MOSI, SD_CS);
    if (!SD.begin(SD_CS))
    {
        Serial.println("SD failed");
        return;
    }
    scanSongs();
    Serial.println(songs.size());

    out = new AudioOutputI2S();
    out->SetPinout(I2S_BCK, I2S_LRCK, I2S_DIN);
    setVolume();

    shuffleSongs();
    playSong(0);
}

void loop()
{
    handleButtons();

    // go back from the volume screen after 1.5 seconds
    if (volumeShownAt != 0 && millis() - volumeShownAt > 1500)
    {
        volumeShownAt = 0;
        showScreen();
    }

    if (!paused && decoder && decoder->isRunning())
    {
        if (!decoder->loop())
        {
            decoder->stop();
            playSong((current + 1) % songs.size());
        }
    }
}