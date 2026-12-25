#ifndef MATCHING_SMS_INFO_H
#define MATCHING_SMS_INFO_H

/* The SMS popup's input record (KeySMSInput edits it, DrawSMSInput shows it): birth year, sex, month, day. */
struct SmsInfo {
    unsigned short year;
    unsigned char sex;
    unsigned char month;
    unsigned char day;
};
_Static_assert(sizeof(struct SmsInfo) == 6, "sms input record");

extern struct SmsInfo smsinfo;

#endif
