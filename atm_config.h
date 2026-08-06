#ifndef ATM_CONFIG_H
#define ATM_CONFIG_H

#define BANK_NAME "中国银行"
#define MAX_ACCOUNTS 100
#define MAX_RECORDS 500
#define PIN_LENGTH 6
#define MIN_BALANCE 0.01
#define MAX_WITHDRAW 5000
#define INITAIL_CARD_PREFIX "622202"
#define DEBUG_MODE 1
#define SAFE_MODE
#define RATE 0.038

#ifdef DEBUG_MODE
   #define LOG(msg) printf("[DEBUG]:" msg)
   #define SHOW_ALL_ACCOUNTS
#else
   #define LOG(msg)
#endif

#ifdef SAFE_MODE
   #define ENCRYPT_PIN
#endif

#endif
