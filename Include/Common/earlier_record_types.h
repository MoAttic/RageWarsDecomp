#ifndef COMMON_EARLIER_RECORD_TYPES_H
#define COMMON_EARLIER_RECORD_TYPES_H
/* Two-word link pair of the earlier object table. */
typedef unsigned int ObjectLinkPair[2];
/* Four-word tail entry of the earlier object table. */
typedef unsigned int ObjectTailEntry[4];
/* A pair of five-float rows selected by an earlier pattern entry. */
typedef float EarlierPatternPair[2][5];
/* The four translations of one earlier pickup label. */
typedef const char *EarlyPickupLabel[4];
#endif
