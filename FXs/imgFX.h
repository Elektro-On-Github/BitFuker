#ifndef IMGFX_H
#define IMGFX_H

void hline(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void xorfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void burn(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void bug(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void nintendo3ds_fx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void hard_ghostfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void granuly(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void blacknoise(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void hugedistortion(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void CRTglitch(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void nofx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void strange_burn(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void vline(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void UnstableColorz(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void CircuitBendingBeLike(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void CircuitBending2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void NextXor(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void NextXor2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void CreepyDark(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void ReverzeBuffer(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void AnalogMixVHS(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void AnalogDarkCRT(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void AnalogStrangeStuff(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void AnalogStrangeStuff2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void YellowAndBlue(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);
void RedAndBlue(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width);


#endif