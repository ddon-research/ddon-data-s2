struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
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
    let _e21 = vPos;
    let _e22 = (vec4<f32>(0.5f, -0.5f, -1f, -0f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = v2_;
    let _e34 = textureSample(t0_, s0_, _e29.xy);
    r1_ = _e34;
    let _e37 = r1_;
    let _e40 = r1_;
    let _e49 = ((_e37.xyxy * _e40.xyxy) + vec4<f32>(0.5f, -0.5f, -1f, -0f).yyyy);
    r0_.z = _e49.z;
    r0_.w = _e49.w;
    let _e56 = r0_;
    let _e58 = v1_;
    let _e60 = (_e56 * _e58.wwww);
    r0_.z = _e60.z;
    r0_.w = _e60.w;
    let _e67 = r0_;
    let _e70 = c[1];
    let _e73 = r0_;
    let _e76 = ((_e67 * _e70.zwzw) + _e73.zwzw);
    r0_.x = _e76.x;
    r0_.y = _e76.y;
    let _e83 = r0_;
    let _e86 = c[3];
    let _e87 = max(_e83, _e86);
    r2_.x = _e87.x;
    r2_.y = _e87.y;
    let _e95 = c[3];
    let _e98 = r2_;
    let _e99 = min(_e95.zwzw, _e98);
    r0_.x = _e99.x;
    r0_.y = _e99.y;
    let _e106 = r0_;
    let _e111 = textureSample(t1_, s1_, _e106.xy);
    r0_ = _e111;
    let _e114 = r0_;
    let _e116 = r0_;
    let _e117 = (_e114 * _e116);
    r1_.x = _e117.x;
    r1_.y = _e117.y;
    r1_.z = _e117.z;
    let _e126 = r1_;
    let _e128 = v0_;
    r0_ = (_e126 * _e128);
    let _e132 = v0_;
    let _e135 = r1_;
    let _e140 = c[2];
    r1_.x = ((_e132.wwww * -(_e135.wwww)) + _e140.xxxx).x;
    let _e148 = r1_;
    r1_ = select(vec4<f32>(0.5f, -0.5f, -1f, -0f).wwww, vec4<f32>(0.5f, -0.5f, -1f, -0f).zzzz, (_e148.xxxx >= vec4(0f)));
    let _e168 = r1_;
    if ((((_e168.x < 0f) || (_e168.y < 0f)) || (_e168.z < 0f)) || (_e168.w < 0f)) {
        discard;
    }
    let _e182 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e182.xxxx.w))).x;
    let _e192 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e192.yyyy.w))).y;
    let _e202 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e202.zzzz.w))).z;
    let _e212 = r0_;
    oC0_.x = vec4((1f / _e212.xxxx.w)).x;
    let _e222 = r0_;
    oC0_.y = vec4((1f / _e222.yyyy.w)).y;
    let _e232 = r0_;
    oC0_.z = vec4((1f / _e232.zzzz.w)).z;
    let _e242 = r0_;
    oC0_.w = _e242.wwww.w;
    let _e248 = oC0_;
    return Output(_e248);
}
