struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e15 = v2_;
    let _e20 = textureSample(t0_, s0_, _e15.xy);
    r0_ = _e20;
    let _e23 = r0_;
    let _e26 = v0_;
    r0_.x = (_e23.wwww * _e26.wwww).x;
    let _e33 = r0_;
    let _e37 = c[3];
    r0_.y = (_e33.xxxx * _e37.wwww).y;
    let _e45 = c[3];
    r0_.w = _e45.wwww.w;
    let _e51 = r0_;
    let _e54 = r0_;
    let _e59 = c[1];
    r0_.x = ((_e51.xxxx * -(_e54.wwww)) + _e59.xxxx).x;
    let _e67 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e67.xxxx >= vec4(0f)));
    let _e87 = r1_;
    if ((((_e87.x < 0f) || (_e87.y < 0f)) || (_e87.z < 0f)) || (_e87.w < 0f)) {
        discard;
    }
    let _e107 = vPos;
    let _e109 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e107.xyyw);
    r0_.x = _e109.x;
    r0_.z = _e109.z;
    let _e116 = r0_;
    let _e119 = c[4];
    let _e121 = (_e116 * _e119.xyyw);
    r0_.x = _e121.x;
    r0_.z = _e121.z;
    let _e128 = r0_;
    let _e129 = _e128.xzzw;
    let _e134 = textureSample(t1_, s1_, _e129.xy);
    r1_ = _e134;
    let _e137 = r0_;
    let _e141 = c[2];
    let _e144 = r1_;
    r0_.x = ((_e137.yyyy * _e141.xxxx) + -(_e144.xxxx)).x;
    let _e153 = r0_;
    let _e157 = c[4];
    r0_.x = (_e153.xxxx + -(_e157.zzzz)).x;
    let _e165 = r0_;
    r1_ = (_e165.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e176 = r1_;
    if ((((_e176.x < 0f) || (_e176.y < 0f)) || (_e176.z < 0f)) || (_e176.w < 0f)) {
        discard;
    }
    let _e191 = c[4];
    r0_.z = _e191.zzzz.z;
    let _e197 = r0_;
    let _e201 = c[2];
    let _e204 = r0_;
    r0_.x = saturate(((_e197.yyyy * _e201.xxxx) + _e204.zzzz)).x;
    let _e213 = r0_;
    let _e217 = c[5];
    r0_ = (_e213.xxxx + -(_e217.zzzz));
    let _e223 = r0_;
    if ((((_e223.x < 0f) || (_e223.y < 0f)) || (_e223.z < 0f)) || (_e223.w < 0f)) {
        discard;
    }
    let _e238 = c[6];
    let _e240 = v1_;
    let _e242 = (_e238 + -(_e240));
    r0_.x = _e242.x;
    r0_.y = _e242.y;
    r0_.z = _e242.z;
    let _e251 = r0_;
    let _e253 = r0_;
    r0_.x = vec4(dot(_e251.xyz, _e253.xyz)).x;
    let _e262 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e262.xxxx.w))).x;
    let _e272 = r0_;
    r0_.x = vec4((1f / _e272.xxxx.w)).x;
    let _e282 = r0_;
    let _e286 = c[6];
    r0_.x = (_e282.xxxx * _e286.wwww).x;
    let _e293 = r0_;
    let _e296 = r0_;
    r0_.y = (_e293.xxxx * _e296.xxxx).y;
    let _e303 = r0_;
    oC0_.x = _e303.x;
    oC0_.y = _e303.y;
    let _e315 = -(vec4<f32>(-1f, -0f, 0.5f, 1f).xyyx);
    oC0_.z = _e315.z;
    oC0_.w = _e315.w;
    let _e322 = oC0_;
    return Output(_e322);
}
