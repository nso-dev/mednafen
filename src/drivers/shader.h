#ifndef __MDFN_DRIVERS_SHADER_H
#define __MDFN_DRIVERS_SHADER_H

#include <map>

enum ShaderType
{
	SHADER_NONE = 0,
	SHADER_SCALE2X,
	SHADER_SABR,
        SHADER_AUTOIP,
	SHADER_AUTOIPSHARPER,
	SHADER_IPSHARPER,
        SHADER_IPXNOTY,
        SHADER_IPXNOTYSHARPER,
        SHADER_IPYNOTX,
        SHADER_IPYNOTXSHARPER,

	SHADER_GOAT,
	SHADER_NSOCRT,	// NSO: "CRT Geometry" (GLSL file named by NSO_CRTGEOM_SHADER)
};

struct ShaderParams
{
	float goat_hdiv;
	float goat_vdiv;
	float goat_tp;
	enum
	{
	 GOAT_MASKPAT_BORG = 0,
	 GOAT_MASKPAT_GOATRON,
	 GOAT_MASKPAT_GOATRONPRIME,
	 GOAT_MASKPAT_SLENDERMAN,
	};
	unsigned goat_pat;
	bool goat_slen;
	bool goat_fprog;
};

class OpenGL_Blitter;
class OpenGL_Blitter_Shader
{
 public:

 OpenGL_Blitter_Shader(OpenGL_Blitter *in_oblt, ShaderType pixshader, const ShaderParams& in_params);
 ~OpenGL_Blitter_Shader();

 void ShaderBegin(const int gl_screen_w, const int gl_screen_h, const MDFN_Rect *rect, const MDFN_Rect *dest_rect, int tw, int th, int orig_tw, int orig_th, unsigned rotated);
 void ShaderEnd(void);
 bool ShaderNeedsBTIP(void);
 bool ShaderNeedsProperIlace(void);

 private:

 struct CompiledShader
 {
  GLhandleARB v, f, p;
  bool v_valid, f_valid, p_valid;
 };

 enum { CSP_COUNT = 8 };

 void Cleanup(void);
 void SLP(GLhandleARB moe);
 void CompileShader(CompiledShader &s, const char *vertex_prog, const char *frag_prog);

 ShaderType OurType;
 CompiledShader CSP[CSP_COUNT];
 OpenGL_Blitter* const oblt;

 const ShaderParams params;

 std::string NsoCrtSource;
 float NsoCrtScan;
 // NSO: the fine settings (12 values + "angle set"), re-read when the file named by NSO_CRTGEOM_PARAMS changes
 float NsoCrtP[13];
 std::string NsoCrtParamsPath;
 long long NsoCrtParamsStamp;
 unsigned NsoCrtPollCount;
 void NsoCrtPollParams(void);
 GLuint NsoCrtFbo, NsoCrtColor, NsoCrtBlitP;
 int NsoCrtIw, NsoCrtIh;
 int NsoCrtDest[4];
 int NsoCrtSw, NsoCrtSh;
 int NsoCrtPrevTex, NsoCrtScissor;
 void *NsoCrtGL[10];
 void NsoCrtEnsure(int w, int h);
 void UpdateGoatMask(const unsigned rotated);
 unsigned GoatMaskLastRot;
};

#endif
