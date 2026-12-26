/* RATESPLIT (speed split, as in TGSpeechBox and OpenTV): the phonetics never speak faster than RS_TOP
   words a minute, where DECtalk still says everything well; anything faster is the same speech played
   through faster by shortening the vocal tract's frames (pitch and formants are unchanged). Sung notes keep
   their own lengths. */
#ifndef RATESPLIT_H
#define RATESPLIT_H
/* ALLFIX (2026-12-25): the smooth head size (Klattara) and the speed split are on in every build of this tree */
#ifndef NO_ALLFIX
#ifndef RATESPLIT
#define RATESPLIT
#endif
#ifndef HSKLATT
#define HSKLATT
#endif
#endif
#ifndef RS_TOP
#define RS_TOP 180
#endif
/* one range for every build: 20 to 960 words a minute (the phonetics speak between 75 and RS_TOP; slower than
   75 the frames are lengthened, faster than RS_TOP shortened) */
#ifndef RS_MIN
#define RS_MIN 20
#endif
#ifndef RS_MAX
#define RS_MAX 960
#endif
#ifdef RATESPLIT
#define RS_CLAMP(v) ((v) < RS_MIN ? RS_MIN : (v) > RS_MAX ? RS_MAX : (v))
#define RS_SET(k,v) { int rs_v_ = RS_CLAMP((int)(v)); (k)->sprate_req = (short)rs_v_; (k)->sprate = (short)(rs_v_ > RS_TOP ? RS_TOP : rs_v_ < 75 ? 75 : rs_v_); }
#else
#define RS_SET(k,v) { (k)->sprate_req = (short)(v); (k)->sprate = (short)(v); }
#endif
/* Slow rates: DECtalk turned phrase boundaries into commas (and counted more phrases) below 140 wpm, which
   is the "phrase prediction" heard at slow rates; the phrasing rules now see the normal rate, and only the
   lengths slow down. */
#ifdef RATESPLIT
#define RS_PHRASE(r) ((r) < 180 ? 180 : (r))
#else
#define RS_PHRASE(r) (r)
#endif
#endif
