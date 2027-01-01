const int pot_pin  = A0;
const int batt_pin = A1;
const int pwm_pin  = 10;

const unsigned long ramp_dt   = 15;   
const unsigned long serial_dt = 250;  


const float v_scale   = 3.0;
const float v_cutoff  = 9.6;         
const float v_recover = 10.0;         

int cur_pwm = 0;
int tgt_pwm = 0;
bool batt_low = false;

unsigned long last_ramp   = 0;
unsigned long last_serial = 0;

void setup() {
  pinMode(pwm_pin, OUTPUT);
  analogWrite(pwm_pin, 0);            
  Serial.begin(9600);
}

void loop() {
 
  int raw_pot = analogRead(pot_pin);
  tgt_pwm = map(raw_pot, 0, 1023, 0, 255);

  
  if (tgt_pwm < 8) {
    tgt_pwm = 0;
  }

  
  int raw_batt = analogRead(batt_pin);
  float v_batt = (raw_batt * 5.0 / 1023.0) * v_scale;

  if (v_batt < v_cutoff) {
    batt_low = true;
  } else if (v_batt > v_recover) {
    batt_low = false;
  }

  
  if (batt_low) {
    tgt_pwm = 0;
  }

  unsigned long t_now = millis();

  
  if (t_now - last_ramp >= ramp_dt) {
    last_ramp = t_now;

    if (cur_pwm < tgt_pwm) {
      cur_pwm++;
    } else if (cur_pwm > tgt_pwm) {
      cur_pwm--;
    }

    analogWrite(pwm_pin, cur_pwm);
  }

  
  if (t_now - last_serial >= serial_dt) {
    last_serial = t_now;
    float duty_pct = (cur_pwm * 100.0) / 255.0;

    Serial.print("Duty: ");
    Serial.print(duty_pct, 1);
    Serial.print("%  |  Batt: ");
    Serial.print(v_batt, 2);
    Serial.print("V");

    if (batt_low) {
      Serial.print("  [LOW BATTERY - STOPPED]");
    }
    Serial.println();
  }
}