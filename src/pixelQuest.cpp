

  #include <avr/interrupt.h>
  #include <avr/io.h>
  #include <util/delay.h>
  #include "timerISR.h"
  #include "helper.h"
  #include "periph.h"
  #include "LCD.h"
  #include <stdlib.h>
  #include <string.h>
  #include <stdio.h>
  //#include "serialATmega.h"

  #define NUM_TASKS 7

  typedef struct _task{
    signed 	 char state; 		//Task's current state
    unsigned long period; 		//Task period
    unsigned long elapsedTime; 	//Time elapsed since last task tick
    int (*TickFct)(int); 		//Task tick function
  } task;

  const unsigned long TASK1_PERIOD = 50;
  const unsigned long TASK2_PERIOD = 50;
  const unsigned long TASK3_PERIOD = 50;
  const unsigned long TASK4_PERIOD = 50;
  const unsigned long TASK5_PERIOD = 1;
  const unsigned long TASK6_PERIOD = 100;
  const unsigned long TASK7_PERIOD = 1;
  const unsigned long GCD_PERIOD = findGCD(TASK1_PERIOD, findGCD(TASK2_PERIOD, findGCD(TASK3_PERIOD, findGCD(TASK4_PERIOD, findGCD(TASK5_PERIOD, findGCD(TASK6_PERIOD, TASK7_PERIOD))))));

  task tasks[NUM_TASKS];

  void TimerISR() {
    for ( unsigned int i = 0; i < NUM_TASKS; i++ ) {                   // Iterate through each task in the task array
      if ( tasks[i].elapsedTime == tasks[i].period ) {           // Check if the task is ready to tick
        tasks[i].state = tasks[i].TickFct(tasks[i].state); // Tick and set the next state for this task
        tasks[i].elapsedTime = 0;                          // Reset the elapsed time for the next tick
      }
      tasks[i].elapsedTime += GCD_PERIOD;                        // Increment the elapsed time by GCD_PERIOD
    }
  }

  enum LCD_States { L_START, L_TITLE, L_INTRO, L_GENERATE, L_ENCOUNTER, L_MENU, L_PLAY, L_HEAL, L_RESULT, L_ENEMY, L_WIN, L_GAMEOVER, L_COMPLETE, L_RESTART };
  enum Joy_States { J_START, J_READ, J_NEUTRAL };
  enum Button_States { B_START, B_PRESS, B_RELEASE };
  enum RythmStates { R_START, R_SEQUENCE, R_WAIT, R_SETUP, R_PLAY, R_FINISH };
  enum MatrixStates { M_START, M_UPDATE };
  enum ColorStates { C_START, C_UPDATE };
  enum LEDStates { LED_START, LED_ON, LED_OFF };

  uint8_t upArrow[8] = {
      0b00100,
      0b01110,
      0b10101,
      0b00100,
      0b00100,
      0b00100,
      0b00100,
      0b00000
  };

  uint8_t downArrow[8] = {
      0b00100,
      0b00100,
      0b00100,
      0b00100,
      0b10101,
      0b01110,
      0b00100,
      0b00000
  };

  uint8_t leftArrow[8] = {
      0b00000,
      0b00100,
      0b01000,
      0b11111,
      0b01000,
      0b00100,
      0b00000,
      0b00000
  };

  uint8_t rightArrow[8] = {
      0b00000,
      0b00100,
      0b00010,
      0b11111,
      0b00010,
      0b00100,
      0b00000,
      0b00000
  };

  typedef struct {
      char name[16];
      signed char health;
      unsigned char attackDamage;
      unsigned int regeneration;
  } Enemy;

  Enemy enemies[] = {
      {"Godfrey", 15, 3, 2},
      {"Morgott", 12, 3, 2},
      {"Radahn", 18, 5, 3},
      {"Malenia", 20, 4, 2},
      {"Bayle", 24, 5, 1},
      {"Rykard", 24, 2, 3},
      {"Radagon", 15, 4, 2},
      {"Rellana", 10, 8, 2}
  };

  char currentEnemy[16];
  signed char enemyHealth = 0;
  unsigned char enemyAttackDmg = 0;
  unsigned char enemyRegen = 0;
  unsigned char randEnemy;
  unsigned char randChoice;

  signed char playerHealth = 24;
  unsigned char playerAttackDmg = 6;
  unsigned char playerRegen = 4;

  unsigned int score = 0;
  unsigned int roundScore = 0;
  unsigned int streak = 0;
  float multiplier = 1;
  unsigned char critChance;
  unsigned int enemiesDefeated = 0;

  char arrowSequence[10];
  char rowDisplay[16];
  char directions[] = {'U', 'D', 'L', 'R'};
  bool startRythm = 0;

  signed int readingX = 0;
  signed int readingY = 0;
  char page = 0;
  char previousPage = -1;

  char selectedChoice = 0;
  char direction = 'Q';

  bool is_pressed = 0;

  bool hardReset = 0;
  unsigned char indexCnt = 0;
  unsigned char indexCheck = 0;
  bool stopChecking = 0;
  unsigned int cnt = 0;
  char str[16];
  bool empty = 1;

  unsigned char tooEarly = 0;
  unsigned char tooLate = 0;
  unsigned char earlyMin = 0;
  unsigned char earlyMax = 0;
  unsigned char lateMin = 0;
  unsigned char lateMax = 0;
  unsigned char perfectMin = 0;
  unsigned char perfectMax = 0;

  unsigned char matrixLED = 0;
  unsigned char matrixRow = 0;
  unsigned char matrixCol = 0;
  unsigned char rowCommand = 0x00;
  unsigned char colCommand = 0x00;

  unsigned char low = 0;
  unsigned char high = 0;
  char color[10] = "";
  bool critHit = 0;
  bool hit = 0;
  bool heal = 0;
  signed char prevStreak = 0;
  unsigned char j = 0;

  int TickFct_LCD(int state) {
      switch(state) {
          case L_START: 
              state = L_TITLE;
              break;

          case L_TITLE:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if (is_pressed) { 
                state = L_INTRO;
                is_pressed = 0;
                previousPage = -1;
                page = 0;
              }

              else { 
                state = L_TITLE;
              }
            
              break;
              
          case L_INTRO:
              if(hardReset) {
                state = L_START;
              }
              
              else if (page >= 3) {
                is_pressed = 0;
                page = 0;
                previousPage = -1;
                state = L_GENERATE;
              }

              else if (is_pressed) {
                page++;
                is_pressed = 0;
                state = L_INTRO;
              }

              else {
                state = L_INTRO;
              }
              break;

          case L_GENERATE:
              state = L_ENCOUNTER;
              break;

          case L_ENCOUNTER:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if (page >= 2) {
                is_pressed = 0;
                page = 0;
                previousPage = -1;
                state = L_MENU;
              }

              else if (is_pressed) {
                page++;
                is_pressed = 0;
                state = L_ENCOUNTER;
              }

              else {
                state = L_ENCOUNTER;
              }
              break;

          case L_MENU:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(is_pressed) {
                is_pressed = 0;
                
                if(selectedChoice == 0) {
                  previousPage = -1;
                  page = 0;
                  state = L_PLAY;
                  startRythm = 1;
                  lcd_clear();
                  lcd_goto_xy(1, 2);
                  lcd_write_character(0);
                  
                  playerAttackDmg = 6;
                  tooEarly = 2;
                  tooLate = 9;
                  earlyMin = 3;
                  earlyMax = 4;
                  lateMin = 6;
                  lateMax = 9;
                  perfectMin = 4;
                  perfectMax = 6;
                }

                else if(selectedChoice == 1) {
                  page = 0;
                  previousPage = -1;
                  state = L_HEAL;
                }

                else if(selectedChoice == 2) {
                  page = 0;
                  previousPage = -1;
                  state = L_PLAY;
                  startRythm = 1;
                  lcd_clear();
                  lcd_goto_xy(1, 2);
                  lcd_write_character(0);

                  playerAttackDmg = 8;
                  tooEarly = 3;
                  tooLate = 8;
                  earlyMin = 4;
                  earlyMax = 4;
                  lateMin = 6;
                  lateMax = 8;
                  perfectMin = 5;
                  perfectMax = 5;
                }

              }

              else {
                state = L_MENU;
              }
              break;

          case L_PLAY:
              if(startRythm == 0 ) {
                state = L_RESULT;
              }

              else {
                state = L_PLAY;
              }

              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }
              break;

          case L_HEAL:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(is_pressed) {
                is_pressed = 0;
                previousPage = -1;
                page = 0;
                state = L_ENEMY;
              }
              break; 

          case L_ENEMY:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(is_pressed) {
                is_pressed = 0;
                page = 0;
                previousPage = -1;

                if(playerHealth <= 0) {
                  state = L_GAMEOVER;
                }

                else {
                  state = L_MENU;
                }
              }

              break;

          case L_RESULT:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(is_pressed) {
                  is_pressed = 0;
                  previousPage = -1;
                  page = 0;
                  
                  if(enemyHealth <= 0) {
                    state = L_WIN;
                    enemiesDefeated += 1;
                    if(currentEnemy == "Godfrey" || currentEnemy == "Morgott") {
                      score += 2000;
                    }

                    else if(currentEnemy == "Radahn" || currentEnemy == "Malenia" || currentEnemy == "Bayle") {
                      score += 5000;
                    }

                    else if(currentEnemy == "Rellana") {
                        score += 4000;
                    }

                    else {
                      score += 3000;
                    }
                      }

                  else {
                    state = L_ENEMY;
                  }
              }
              break;

          case L_WIN:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(page >= 2) {
                is_pressed = 0;
                previousPage = -1;
                page = 0;
                

                if(score > 0) {//score to win
                  state = L_COMPLETE;
                }

                else {
                  state = L_GENERATE;
                }
              }

              else if(is_pressed) {
                is_pressed = 0;
                page++;
                state = L_WIN;
              }
              break;

          case L_GAMEOVER:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(page >= 2) {
                is_pressed = 0;
                previousPage = -1;
                page = 0;
                state = L_RESTART;
              }

              else if(is_pressed) {
                is_pressed = 0;
                page++;
                state = L_GAMEOVER;
              }
              break;

          case L_COMPLETE:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(page >= 2) {
                is_pressed = 0;
                page = 0;
                previousPage = -1;
                state = L_RESTART;
              }

              else if(is_pressed) {
                is_pressed = 0;
                page++;
                state = L_COMPLETE;
              }
 
              break;

          case L_RESTART:
              if(hardReset) {
                hardReset = 0;
                state = L_START;
              }

              else if(is_pressed) {
                is_pressed = 0;
                page = 0;
                previousPage = -1;
                state = L_START;
              }

              break;
          
          default:
              break;
        }

      switch(state) {
          case L_START:
              playerHealth = 24;
              score = 0;
              roundScore = 0;
              streak = 0;
              enemiesDefeated = 0;
              score = 0;
              page = 0;
              previousPage = -1;
              selectedChoice = 0;
              enemyHealth = 0;
              hit = 0;
              critHit = 0;
              heal = 0;
              break;

          case L_TITLE:
              if(previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 2);
                  lcd_write_str("PIXEL QUEST");
                  lcd_goto_xy(1, 5);
                  lcd_write_str(">Start");
                  lcd_goto_xy(1,5);
              }
              break;

          case L_INTRO:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 1);
                  lcd_write_str("Welcome, Hero!");
                  lcd_goto_xy(1, 0);
                  lcd_write_str("Start your quest>");
                  lcd_goto_xy(1,16);
              }

              else if (page == 1 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 1);
                  lcd_write_str("Defeat enemies");
                  lcd_goto_xy(1, 0);
                  lcd_write_str("and win points >");
                  lcd_goto_xy(1,15);
              }

              else if (page == 2 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 0);
                  lcd_write_str("Your first enemy");
                  lcd_goto_xy(1, 0);
                  lcd_write_str("is approaching >");
                  lcd_goto_xy(1,15);
              }
              break;

          case L_GENERATE:
              randEnemy = rand() % 8;
              strcpy(currentEnemy, enemies[randEnemy].name);
              enemyHealth = enemies[randEnemy].health;
              enemyAttackDmg = enemies[randEnemy].attackDamage;
              enemyRegen = enemies[randEnemy].regeneration;

          case L_ENCOUNTER:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 2);
                  lcd_write_str("Enemy found!");
                  lcd_goto_xy(1, 0);
                  lcd_write_str(currentEnemy);
                  lcd_write_str("...");
                  lcd_goto_xy(1,15);
                  lcd_write_str(">");
                  lcd_goto_xy(1,15);
              }

              else if (page == 1 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 0);
                  lcd_write_str(currentEnemy);
                  sprintf(str, " HP:%u", enemyHealth);
                  lcd_goto_xy(0, 10);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 0);
                  sprintf(str, "DMG:%u", enemyAttackDmg);
                  lcd_write_str(str);
                  sprintf(str, "  Regen:%u", enemyRegen);
                  lcd_write_str(str);
                  lcd_goto_xy(1,15);
                  lcd_write_str(">");
                  lcd_goto_xy(1,15);
              }
              break;

          case L_MENU:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 5);
                  lcd_write_str("Attack");
                  lcd_goto_xy(1, 0);
                  lcd_write_str("Heal       Spell");
                  lcd_goto_xy(1, 7);
                  lcd_write_character(1); 
                  lcd_goto_xy(1, 16);
                  selectedChoice = -1;
              }

              if(direction == 'R') {
                  lcd_goto_xy(1, 7);
                  lcd_write_character(3); 
                  lcd_goto_xy(1, 16);
                  direction = 'Q';
                  selectedChoice = 2;
              }

              else if(direction == 'L') {
                  lcd_goto_xy(1, 7);
                  lcd_write_character(2); 
                  lcd_goto_xy(1, 16);
                  direction = 'Q';
                  selectedChoice = 1;
              }

              else if(direction == 'U') {
                  lcd_goto_xy(1, 7);
                  lcd_write_character(0); 
                  lcd_goto_xy(1, 16);
                  direction = 'Q';
                  selectedChoice = 0;
              }
              break;

          case L_PLAY:
              lcd_goto_xy(0, 0);

              for(int i = 0; i < 16; i++) {
                  switch(rowDisplay[i]) {
                    case 'U':
                      lcd_write_character(0);
                      break;

                    case 'D':
                      lcd_write_character(1);
                      break;

                    case 'L':
                      lcd_write_character(2);
                      break;

                    case 'R':
                      lcd_write_character(3);
                      break;

                    case ' ':
                      lcd_write_character(' ');
                      break;

                    default:
                      break;
                  }
              }

              break;

          case L_HEAL:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  heal = 1;
                  playerHealth += playerRegen;
                  if(playerHealth > 24) {
                    playerHealth = 24;
                  }

                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 1);
                  sprintf(str, "You healed %u", playerRegen);
                  lcd_write_str(str);
                  lcd_write_str(" hp");
                  lcd_goto_xy(1, 5);
                  sprintf(str, "HP: %u", playerHealth);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
              }
              break;

          case L_ENEMY:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  randChoice = rand() % 11;

                  if(enemyHealth <= (0.3*enemies[randEnemy].health)) {
                      if(randChoice <= 5) {
                          lcd_clear();
                          lcd_goto_xy(0, 1);
                          sprintf(str, currentEnemy);
                          lcd_write_str(str);
                          lcd_write_str(" heals");
                          lcd_goto_xy(1, 4);
                          sprintf(str, "for %u", enemyRegen);
                          lcd_write_str(str);
                          lcd_write_str(" hp");
                          lcd_goto_xy(1, 15);
                          lcd_write_str(">"); 
                          lcd_goto_xy(1, 15);
                          enemyHealth += enemyRegen;
                          heal = 1;
                      }

                      else {
                          lcd_clear();
                          lcd_goto_xy(0, 0);
                          sprintf(str, currentEnemy);
                          lcd_write_str(str);
                          lcd_write_str(" attacks");
                          lcd_goto_xy(1, 4);
                          sprintf(str, "for %u", enemyAttackDmg);
                          lcd_write_str(str);
                          lcd_write_str(" hp");
                          lcd_goto_xy(1, 15);
                          lcd_write_str(">"); 
                          lcd_goto_xy(1, 15);
                          playerHealth -= enemyAttackDmg;
                          hit = 1;
                      }
                  }

                  if(enemyHealth <= (0.6*enemies[randEnemy].health)) {
                      if(randChoice <= 3) {
                          lcd_clear();
                          lcd_goto_xy(0, 1);
                          sprintf(str, currentEnemy);
                          lcd_write_str(str);
                          lcd_write_str(" heals");
                          lcd_goto_xy(1, 5);
                          sprintf(str, "for %u", enemyRegen);
                          lcd_write_str(str);
                          lcd_write_str(" hp");
                          lcd_goto_xy(1, 15);
                          lcd_write_str(">"); 
                          lcd_goto_xy(1, 15);
                          enemyHealth += enemyRegen;
                          heal = 1;
                      }

                      else {
                          lcd_clear();
                          lcd_goto_xy(0, 0);
                          sprintf(str, currentEnemy);
                          lcd_write_str(str);
                          lcd_write_str(" attacks");
                          lcd_goto_xy(1, 4);
                          sprintf(str, "for %u", enemyAttackDmg);
                          lcd_write_str(str);
                          lcd_write_str(" hp");
                          lcd_goto_xy(1, 15);
                          lcd_write_str(">"); 
                          lcd_goto_xy(1, 15);
                          playerHealth -= enemyAttackDmg;
                          hit = 1;
                      }
                      
                  }

                  else {
                      lcd_clear();
                      lcd_goto_xy(0, 0);
                      sprintf(str, currentEnemy);
                      lcd_write_str(str);
                      lcd_write_str(" attacks");
                      lcd_goto_xy(1, 4);
                      sprintf(str, "for %u", enemyAttackDmg);
                      lcd_write_str(str);
                      lcd_write_str(" hp");
                      lcd_goto_xy(1, 15);
                      lcd_write_str(">"); 
                      lcd_goto_xy(1, 15);
                      playerHealth -= enemyAttackDmg;
                      hit = 1;
                  }

                  if(enemyHealth > enemies[randEnemy].health) {
                      enemyHealth = enemies[randEnemy].health;
                  }
              }
              break;

          case L_RESULT:
              if (page == 0 && previousPage != page) {
                  //serial_println(roundScore);
                  previousPage = page;
                  lcd_clear();
                  if(multiplier == 1.5) {
                    lcd_goto_xy(0, 0);
                    lcd_write_str("Critical hit for ");
                    lcd_goto_xy(1, 6);
                    sprintf(str, "%u", (int)(playerAttackDmg * multiplier));
                    lcd_write_str(str);
                    lcd_write_str("!!");
                    lcd_goto_xy(1, 15);
                    lcd_write_str(">"); 
                    lcd_goto_xy(1, 15);
                    critHit = 1;
                    enemyHealth -= (playerAttackDmg*multiplier);
                  }

                  else if( multiplier == 1) {
                    lcd_goto_xy(0, 2);
                    lcd_write_str("You hit the ");
                    lcd_goto_xy(1, 0);
                    sprintf(str, "enemy for %u", (int)(playerAttackDmg * multiplier));
                    lcd_write_str(str);
                    lcd_write_str(" hp");
                    lcd_goto_xy(1, 15);
                    lcd_write_str(">"); 
                    lcd_goto_xy(1, 15);
                    hit = 1;
                    enemyHealth -= (playerAttackDmg*multiplier);
                  }

                  else {
                    lcd_goto_xy(0, 1);
                    lcd_write_str("You missed...");
                    lcd_goto_xy(1, 15);
                    lcd_write_str(">"); 
                    lcd_goto_xy(1, 15);
                  }
              }
              break;

          case L_WIN:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 2);
                  lcd_write_str("You defeated ");
                  lcd_goto_xy(1, 2);
                  sprintf(str, currentEnemy);
                  lcd_write_str(str);
                  lcd_write_str("!!");
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
              }

              else if( page == 1 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 3);
                  sprintf(str, "Score: %u", score);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
              }
              break;

          case L_GAMEOVER:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 1);
                  lcd_write_str("You were slain");
                  lcd_goto_xy(1, 3);
                  sprintf(str, "by %s", currentEnemy);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
                  selectedChoice = -1;
              }

              else if (page == 1 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 0);
                  sprintf(str, "Enemies slain:%u", enemiesDefeated);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 4);
                  sprintf(str, "Score: %u", score);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
                  selectedChoice = -1;
              }
              break;

          case L_COMPLETE:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 3);
                  lcd_write_str("You Won!!! ");
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
              }

              else if( page == 1 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 0);
                  sprintf(str, "Enemies Slain:%u", enemiesDefeated);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 2);
                  sprintf(str, "Score: %u", score);
                  lcd_write_str(str);
                  lcd_goto_xy(1, 15);
                  lcd_write_str(">"); 
                  lcd_goto_xy(1, 15);
              }
              break;

          case L_RESTART:
              if (page == 0 && previousPage != page) {
                  previousPage = page;
                  lcd_clear();
                  lcd_goto_xy(0, 4);
                  lcd_write_str("Restart?");
                  lcd_goto_xy(0, 3);
                  lcd_write_str(">"); 
                  lcd_goto_xy(0, 3);
                  selectedChoice = -1;
              }
              break;

          default:
              break;
      }
      return state;
  }

  int TickFct_Joy(int state) {
      switch(state) {
          case J_START: 
              state = J_READ;
              break;

          case J_READ:
              readingX = ADC_read(4);
              readingY = ADC_read(5);

              if(abs(readingX - 512) > abs(readingY - 512)) {
                  if(readingX > 530) {
                      direction = 'R';
                      state = J_NEUTRAL;
                  }

                  else if(readingX < 450) {
                      direction = 'L';
                      state = J_NEUTRAL;
                  }
              }

              else {
                  if(readingY < 530) {
                      direction = 'U';
                      state = J_NEUTRAL;
                  }

                  else if(readingY > 450) {
                      direction = 'D';
                      state = J_NEUTRAL;
                  }
              }
              break;

          case J_NEUTRAL:
              readingX = ADC_read(4);
              readingY = ADC_read(5);

              if(readingX < 530 && readingX > 450 && readingY < 530 && readingY > 450) {
                state = J_READ;
              }

              else {
                state = J_NEUTRAL;
              }

              break;

          default:
              break;
        }

      switch(state) {
          case J_START:
              break;

          case J_READ:
              break;

          default:
              break;
      }
      return state;
  }

  int TickFct_Button(int state) {
      switch(state){
          case B_START:
              state = B_PRESS;
              break;

          case B_PRESS:
              if(GetBit(PINB, 0)) {
                  hardReset = 1;
                  state = B_START;
              }

              else if(GetBit(PIND, 4)) {
                state = B_RELEASE;
              }

              else {
                  state = B_PRESS;
              }
              
              break;

          case B_RELEASE:
              if(!GetBit(PIND, 4)) {
                  is_pressed = 1;
                  state = B_PRESS;
              }

              else {
                  state = B_RELEASE;
              }

              break;

          default:
              break;
      }

      switch(state) {
          case B_START:
              break;

          case B_PRESS:
              break;

          case B_RELEASE:
              break;

          default: 
              break;
      }
      return state;
  }

  int TickFct_Rythm(int state) {
      switch(state){
          case R_START:
              state = R_SEQUENCE;
              break;

          case R_SEQUENCE:
              state = R_WAIT;
              break;

          case R_WAIT:
              if(hardReset) {
                state = R_START;
              }

              else if(startRythm) {
                state = R_SETUP;
              }

              else {
                state = R_WAIT;
              }

              break;

          case R_SETUP:
              if(hardReset) {
                state = R_START;
              }

              else if(indexCnt == 7) {
                cnt = 1;
                state = R_PLAY;
              }
              
              else {
                state = R_SETUP;
              }

              break;

          case R_PLAY:
              empty = 1;
              for(int i = 0; i < 16; i++) {
                  if(rowDisplay[i] != ' ') {
                      empty = 0;
                      break;
                  }
              }

              if(hardReset) {
                state = R_START;
              }

              else if(empty) {
                state = R_FINISH;
                startRythm = 0;
              }

              else {
                state = R_PLAY;
              }
              break;

          case R_FINISH:
              state = R_START;
              break;

          default:
              break;
      }

      switch(state) {
          case R_START:
              startRythm = 0;
              break;

          case R_SEQUENCE:
              indexCnt = 0;
              indexCheck = 0;
              cnt = 0;
              streak = 0;
              prevStreak = 0;
              roundScore = 0;
              stopChecking = 0;

              for(int i = 0; i < 10; i++) {
                  arrowSequence[i] = directions[rand() % 4];
              }

              for(int i = 0; i < 16; i++) {
                rowDisplay[i] = ' ';
              }
              break;

          case R_WAIT:
              
              break;

          case R_SETUP:
              if(cnt %  5 == 0) {
                for(int i = 0; i < 15; i++) {
                  rowDisplay[i] = rowDisplay[i+1];
                }

                if(indexCnt < 10 && cnt % 10 == 0) {
                  rowDisplay[15] = arrowSequence[indexCnt];
                  indexCnt++;
                }

                else {
                  rowDisplay[15] = ' ';
                }
              }
              cnt++;

              break;

          case R_PLAY:
              //serial_println(cnt);
              if(cnt % 5 == 0) {
                for(int i = 0; i < 15; i++) {
                  rowDisplay[i] = rowDisplay[i+1];
                }

                if(indexCnt < 10  && cnt % 10 == 0) {
                  rowDisplay[15] = arrowSequence[indexCnt];
                  indexCnt++;
                }

                else {
                  rowDisplay[15] = ' ';
                }
              }
              
              if((cnt <= tooEarly) && direction != 'Q' && !stopChecking) {
                streak = 0;
                direction = 'Q';
                stopChecking = 1;
              }

              else if((cnt >= tooLate) && !stopChecking) {
                streak = 0;
                direction = 'Q';
                stopChecking = 1;
              }

              else if( ((cnt >= earlyMin && cnt < earlyMax) || (cnt > lateMin && cnt < lateMax)) && direction != 'Q' && !stopChecking) {
                  if(direction == arrowSequence[indexCheck]) {
                      streak += 1;
                      roundScore += 50*streak;
                  }

                  else {
                    streak = 0;
                  }

                  direction = 'Q';
                  stopChecking = 1;
              }

              else if( cnt >= perfectMin && direction != 'Q' && cnt <= perfectMax && !stopChecking) {
                  if(direction == arrowSequence[indexCheck]) {
                      streak += 2;
                      roundScore += 50*streak;
                  }

                  else {
                    streak = 0;
                  }

                  direction = 'Q';
                  stopChecking = 1;
              }

              if(cnt >= 9) {
                  cnt = 0;
                  stopChecking = 0;
                  indexCheck++;
              }
              
              else {
                cnt++;
              }

              break;

          case R_FINISH:
              if(roundScore >= 5000) {
                multiplier = 1.5;
              }

              else if(roundScore >= 3500 && roundScore < 5000) {
                critChance = rand() % 11;
                if(critChance >= 6) {
                  multiplier = 1.5;
                }

                else {
                  multiplier = 1;
                }
              }

              else if(roundScore >= 2500 && roundScore < 3500) {
                critChance = rand() % 11;
                if(critChance >= 9) {
                  multiplier = 1.5;
                }

                else if(critChance <= 1) {
                  multiplier = 0;
                }

                else {
                  multiplier = 1;
                }
              }

              else if(roundScore >= 1000 && roundScore < 2500) {
                critChance = rand() % 11;
                if(critChance <= 2) {
                  multiplier = 0;
                }

                else {
                  multiplier = 1;
                }
              }

              else {
                multiplier = 0;
              }
              startRythm = 0;

              break;

          default: 
              break;
      }
      return state;
  }

  int TickFct_Matrix(int state) {
      switch(state){
          case M_START:
                matrixLED = 0;
                state = M_UPDATE;
                break;

          case M_UPDATE:
                state = M_UPDATE;
                break;

          default:
                break;
      }

      switch(state) {
          case M_START:
                break;

          case M_UPDATE:
                matrixRow = matrixLED / 8;
                matrixCol = matrixLED % 8;
                
                rowCommand = 0x00;
                colCommand = 0xFF;
                shiftRegister(rowCommand, colCommand);

                if(!startRythm) {
                    if(matrixLED <= 23) {
                        if((matrixLED + 1) <= enemyHealth) {
                            rowCommand = (1 << matrixRow);
                            colCommand = ~(1 << matrixCol);
                        }
                    }

                    else {
                        if((64 - matrixLED) <= playerHealth) {  
                            rowCommand = (1 << matrixRow);
                            colCommand = ~(1 << matrixCol);
                        }
                    }

                    shiftRegister(rowCommand, colCommand);

                    if(matrixLED == 23) {
                        matrixLED = 40;
                    }

                    else if(matrixLED == 63) {
                        matrixLED = 0;
                    }

                    else {
                        matrixLED++;
                    }
                }

                break;

          default: 
                break;
      }
      return state;
  }

  int TickFct_Color(int state) {
      switch(state) {
            case C_START:
                state = C_UPDATE;
                break;

            case C_UPDATE:
                state = C_UPDATE;
                break;

            default:
                break;
        }

        switch(state) {
            case C_START:
                break;

            case C_UPDATE:
                if(heal) {
                    heal = 0;
                    strcpy(color, "green");
                    high = 4;
                    low = 1;
                }

                else if(critHit) {
                    critHit = 0;
                    strcpy(color, "red");
                    high = 4;
                    low = 1;
                }

                else if(hit) {
                    hit = 0;
                    strcpy(color, "red");
                    high = 3;
                    low = 2;
                }

                else if(prevStreak != streak) {
                    if(streak <= 0) {
                        prevStreak = -1;
                        strcpy(color, "red");
                        high = 3;
                        low = 2;
                    }

                    else if(streak <= 2) {
                        prevStreak = streak;
                        strcpy(color, "blue");
                        high = 2;
                        low = 3;
                    }

                    else if(streak <= 5) {
                        prevStreak = streak;
                        strcpy(color, "blue");
                        high = 3;
                        low = 2;
                    }

                    else if(streak <= 8) {
                        prevStreak = streak;
                        strcpy(color, "blue");
                        high = 4;
                        low = 1;
                    }

                    else if(streak <= 11) {
                        prevStreak = streak;
                        strcpy(color, "yellow");
                        high = 3;
                        low = 2;
                    }

                    else if(streak <= 14) {
                        prevStreak = streak;
                        strcpy(color, "yellow");
                        high = 4;
                        low = 1;
                    }

                    else if(streak <= 17) {
                        prevStreak = streak;
                        strcpy(color, "purple");
                        high = 3;
                        low = 2;
                    }

                    else if(streak > 17) {
                        prevStreak = streak;
                        strcpy(color, "purple");
                        high = 4;
                        low = 1;
                    }
                }

                else {
                    strcpy(color, "none");
                    high = 0;
                    low = 0;
                }

                break;

            default: 
                break;
      }
      return state;
  }

   int TickFct_LED(int state) {
      switch(state) {
            case LED_START:
                state = LED_ON;
                break;

            case LED_ON:
                if(j >= high) {
                    j = 0;
                    state = LED_OFF;
                }

                else {
                    state = LED_ON;
                }

                break;

            case LED_OFF:
                if(j >= low) {
                    j = 0;
                    state = LED_ON;
                }

                else {
                    state = LED_OFF;
                }

                break;

            default:
                break;
        }

        switch(state) {
            case LED_START:
                break;

            case LED_ON:
                if(strcmp(color, "green") == 0) {
                    PORTD = SetBit(PORTD, 5, 0);
                    PORTD = SetBit(PORTD, 6, 1);
                    PORTD = SetBit(PORTD, 7, 0);
                }

                else if(strcmp(color, "red") == 0) {
                    PORTD = SetBit(PORTD, 5, 1);
                    PORTD = SetBit(PORTD, 6, 0);
                    PORTD = SetBit(PORTD, 7, 0);
                }

                else if(strcmp(color, "blue") == 0) {
                    PORTD = SetBit(PORTD, 5, 0);
                    PORTD = SetBit(PORTD, 6, 1);
                    PORTD = SetBit(PORTD, 7, 1);
                }

                else if(strcmp(color, "yellow") == 0) {
                    PORTD = SetBit(PORTD, 5, 1);
                    PORTD = SetBit(PORTD, 6, 1);
                    PORTD = SetBit(PORTD, 7, 0);
                }

                else if(strcmp(color, "purple") == 0) {
                    PORTD = SetBit(PORTD, 5, 1);
                    PORTD = SetBit(PORTD, 6, 0);
                    PORTD = SetBit(PORTD, 7, 1);
                }

                else if(strcmp(color, "none") == 0) {
                    PORTD = SetBit(PORTD, 5, 0);
                    PORTD = SetBit(PORTD, 6, 0);
                    PORTD = SetBit(PORTD, 7, 0);
                }
                j++;
                break;

            case LED_OFF:
                PORTD = SetBit(PORTD, 5, 0);
                PORTD = SetBit(PORTD, 6, 0);
                PORTD = SetBit(PORTD, 7, 0);
                j++;
                break;

            default: 
                break;
      }
      return state;
  }


  int main(void) {
      DDRC = 0b00001111;
      PORTC = 0b00000000;

      DDRB = 0b00111110;
      PORTB = 0b00000000;

      DDRD = 0b11111100;
      PORTD = 0b00000000;

      //serial_init(9600);
      lcd_init();
      ADC_init(); 
      srand(ADC_read(0));

      lcd_create_char(0, upArrow);
      lcd_create_char(1, downArrow);
      lcd_create_char(2, leftArrow);
      lcd_create_char(3, rightArrow);

      unsigned char i = 0;
      tasks[i].state = L_START;
      tasks[i].period = TASK1_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_LCD;
      i++;
      tasks[i].state = J_START;
      tasks[i].period = TASK2_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_Joy;
      i++;
      tasks[i].state = B_START;
      tasks[i].period = TASK3_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_Button;
      i++;
      tasks[i].state = R_START;
      tasks[i].period = TASK4_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_Rythm;
      i++;
      tasks[i].state = M_START;
      tasks[i].period = TASK5_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_Matrix;
      i++;
      tasks[i].state = C_START;
      tasks[i].period = TASK6_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_Color;
      i++;
      tasks[i].state = LED_START;
      tasks[i].period = TASK7_PERIOD;
      tasks[i].elapsedTime = tasks[i].period;
      tasks[i].TickFct = &TickFct_LED;

      TimerSet(GCD_PERIOD);
      TimerOn();

      while (1) {}

      return 0;
  }
