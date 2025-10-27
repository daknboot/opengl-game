#version 460 core

in vec2 vUV;
out vec4 fragColor;

uniform sampler2D uBase;
uniform sampler2D uMask;
uniform bool uHardEdge;
uniform float uThreshold;

void main()
{
	vec4 base = texture(uBase, vUV);

	float m = texture(uMask, vUV).a;
	float outAlpha = base.a * m;

	if (uHardEdge && m < uThreshold) discard;

	fragColor = vec4(base.rgb, outAlpha);
}
