#version 330 core
in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D screenTexture;
uniform vec2 inverseScreenSize;   // (1/width, 1/height)

#define FXAA_REDUCE_MIN (1.0 / 128.0)
#define FXAA_REDUCE_MUL (1.0 / 8.0)
#define FXAA_SPAN_MAX   8.0

float luma(vec3 c)
{
	return dot(c, vec3(0.299, 0.587, 0.114));
}

void main()
{
	vec2 inv = inverseScreenSize;

	vec3 rgbNW = texture(screenTexture, TexCoords + vec2(-1.0, -1.0) * inv).rgb;
	vec3 rgbNE = texture(screenTexture, TexCoords + vec2( 1.0, -1.0) * inv).rgb;
	vec3 rgbSW = texture(screenTexture, TexCoords + vec2(-1.0,  1.0) * inv).rgb;
	vec3 rgbSE = texture(screenTexture, TexCoords + vec2( 1.0,  1.0) * inv).rgb;
	vec3 rgbM  = texture(screenTexture, TexCoords).rgb;

	float lumaNW = luma(rgbNW);
	float lumaNE = luma(rgbNE);
	float lumaSW = luma(rgbSW);
	float lumaSE = luma(rgbSE);
	float lumaM  = luma(rgbM);

	float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
	float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));

	// Edge direction
	vec2 dir;
	dir.x = -((lumaNW + lumaNE) - (lumaSW + lumaSE));
	dir.y =  ((lumaNW + lumaSW) - (lumaNE + lumaSE));

	float dirReduce = max((lumaNW + lumaNE + lumaSW + lumaSE) * (0.25 * FXAA_REDUCE_MUL),
	                      FXAA_REDUCE_MIN);
	float rcpDirMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + dirReduce);

	dir = clamp(dir * rcpDirMin, vec2(-FXAA_SPAN_MAX), vec2(FXAA_SPAN_MAX)) * inv;

	// Sample along the edge and blend
	vec3 rgbA = 0.5 * (
		texture(screenTexture, TexCoords + dir * (1.0 / 3.0 - 0.5)).rgb +
		texture(screenTexture, TexCoords + dir * (2.0 / 3.0 - 0.5)).rgb);

	vec3 rgbB = rgbA * 0.5 + 0.25 * (
		texture(screenTexture, TexCoords + dir * -0.5).rgb +
		texture(screenTexture, TexCoords + dir *  0.5).rgb);

	float lumaB = luma(rgbB);

	if (lumaB < lumaMin || lumaB > lumaMax)
		FragColor = vec4(rgbA, 1.0);
	else
		FragColor = vec4(rgbB, 1.0);
}
