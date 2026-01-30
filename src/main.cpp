#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void typeWriter(const char* text) {
  // --- TYPING ANIMATION ---
  display.clearDisplay();
  display.setCursor(0, 10);
  
  int len = strlen(text);
  for (int i = 0; i < len; i++) {
    display.print(text[i]);
    display.display();
    delay(30); 
  }
  
  delay(500); // Wait while the full sentence is visible

  // --- ERASING ANIMATION ---
  for (int i = len; i >= 0; i--) {
    display.clearDisplay();
    display.setCursor(0, 10);
    
    // Create a temporary string that gets shorter every loop
    char temp[len + 1];
    strncpy(temp, text, i);
    temp[i] = '\0'; // End the string at the new shorter length
    
    display.print(temp);
    display.display();
    delay(25); // Erasing is usually faster than typing!
  }
}

void setup() {
  Wire.begin(21, 22); 

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    for(;;); 
  }

  display.setTextSize(1); // Set to 1 (1.2 is not valid)
  display.setTextColor(WHITE);
  
  // Max brightness commands
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(255);
}

void loop() {
  typeWriter("There's a saying:");
  typeWriter("Yesterday is history");
  typeWriter("Tomorrow is a mystery");
  typeWriter("But today is a gift");
  typeWriter("That's why its called");
  typeWriter("PRESENT.......!");
  
  delay(2000); 
}