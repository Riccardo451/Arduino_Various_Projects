/* 
 * =========================================================================
 * IU4IRC 07/06/2026 RANDOM MOUSE CLICKER (High Entropy / Anti-Detection)
 * =========================================================================
 * Description: 
 * Simulates realistic human mouse activity using an ATtiny. 
 * To bypass behavioral anti-bot filters, it employs two layers of entropy:
 * 
 * 1. Click Duration: Uses a 3-variable Central Limit Theorem model to 
 *    generate an organic human bell curve centered around ~88ms.
 * 2. Inter-Click Intervals: Employs a multi-modal probability engine 
 *    to mimic shifting human focus, including active clicks (10-30s), 
 *    micro-hesitations/double-clicks (5% chance), and long behavioral 
 *    pauses or "coffee breaks" up to 90 seconds (10% chance).
 * 
 * Target Hardware: ATtiny85 / ATtiny13
 * Hardware Pins:   Physical Pin 7 (PB2) -> Mouse Control FET or Optocoupler
 *                  Physical Pin 5 (PB0) -> Status LED
 * =========================================================================
 */

const uint8_t mouseControl = 2; 
const uint8_t LED = 0;          

void setup() {
  pinMode(mouseControl, OUTPUT);
  pinMode(LED, OUTPUT);
  
  digitalWrite(mouseControl, LOW);
  digitalWrite(LED, LOW);
}

void loop() {

  // Pulling noise from an empty analog pin to seed the randomness
  randomSeed(analogRead(A1));
  
  // 1. Generate a "human-weighted" click duration (Bell Curve simulation)
  // Instead of a flat range, adding two randoms peaks the probability in the middle (~95ms)
  uint16_t clickDuration = random(5, 30) + random(5, 30) + random(30, 80);

  // 2. Execute the click
  digitalWrite(mouseControl, HIGH);   
  digitalWrite(LED, HIGH);
  delay(clickDuration);                       

  // 3. Release the click
  digitalWrite(mouseControl, LOW);    
  digitalWrite(LED, LOW);

  // 4. HIGH ENTROPY DELAY: The anti-detection secret sauce
  // Instead of just waiting 5-15 seconds, we throw in a "human behavior" wild card.
  uint8_t behaviorRoll = random(0, 100);

  if (behaviorRoll < 5) {
    // 5% chance the human "double clicks" or hesitates
    delay(random(100, 300)); 
  } 
  else if (behaviorRoll < 15) {
    // 10% chance the human gets distracted, looks away, or takes a sip of coffee (Long pause)
    delay(random(30000, 90000)); // 30 to 90 seconds
  } 
  else {
    // 85% chance of normal, casual clicking intervals
    delay(random(10000, 30000)); // 10 to 30 seconds
  }
}
