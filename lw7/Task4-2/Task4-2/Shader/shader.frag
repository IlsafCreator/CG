#version 330 core

in vec2 textureCoord;
out vec4 fragColor;

uniform sampler2D textureFrom;
uniform sampler2D textureTo;
uniform float time;
uniform vec2 clickPos;
uniform float waveSpeed = 10;
uniform float waveFrequency = 20;
uniform float wavePower = 0.05;

void main()
{
    float dist = distance(textureCoord, clickPos);
    float wave = sin(dist * waveFrequency - time * waveSpeed) * exp(-(dist * 5.0 + time * 2.0));
    
    vec2 dir = normalize(textureCoord - clickPos);
    vec2 distortedUV = textureCoord + dir * wave * wavePower;
    
    vec4 colorFrom = texture(textureFrom, distortedUV);
    vec4 colorTo = texture(textureTo, distortedUV);
    
    float progress = clamp(time, 0.0, 1.0);
    float brightness = 1.0 - wave * 0.5;
    
    fragColor = mix(colorFrom, colorTo, progress) * brightness;
}
