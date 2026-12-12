struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e10 = c[2];
    let _e12 = (-(_e6) + _e10.zwzw);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    let _e19 = r0_;
    r1_.x = vec4((1f / _e19.xxxx.w)).x;
    let _e29 = r0_;
    r1_.y = vec4((1f / _e29.yyyy.w)).y;
    let _e39 = r1_;
    let _e41 = v1_;
    let _e42 = (_e39 * _e41);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    let _e49 = r0_;
    let _e52 = fract(abs(_e49.xyxy));
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e59 = r0_;
    let _e61 = r0_;
    let _e64 = r0_;
    let _e70 = select(-(_e64.zwzw), _e61.zwzw, (_e59 >= vec4(0f)));
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    let _e77 = r0_;
    let _e80 = c[2];
    let _e84 = c[2];
    let _e85 = mix(_e84, _e80.zwzw, _e77);
    r1_.x = _e85.x;
    r1_.y = _e85.y;
    let _e92 = r1_;
    let _e97 = textureSample(t0_, s0_, _e92.xy);
    r0_ = _e97;
    let _e100 = r0_;
    let _e103 = v0_;
    r0_ = (_e100.yyyy * _e103);
    let _e108 = c[3];
    r1_ = _e108;
    let _e111 = r0_;
    let _e113 = r1_;
    let _e116 = c[4];
    r0_ = ((_e111 * _e113) + _e116);
    let _e121 = v1_;
    let _e122 = _e121.zwzw;
    let _e127 = textureSample(t1_, s1_, _e122.xy);
    r1_ = _e127;
    let _e130 = r0_;
    let _e133 = r1_;
    r1_.y = (_e130.wwww * _e133.xxxx).y;
    let _e140 = r0_;
    let _e143 = r1_;
    let _e148 = c[1];
    r0_.w = ((_e140.wwww * -(_e143.xxxx)) + _e148.xxxx).w;
    let _e156 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e156.wwww >= vec4(0f)));
    let _e176 = r2_;
    if ((((_e176.x < 0f) || (_e176.y < 0f)) || (_e176.z < 0f)) || (_e176.w < 0f)) {
        discard;
    }
    let _e190 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e190.xxxx.w))).x;
    let _e200 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e200.yyyy.w))).y;
    let _e210 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e210.zzzz.w))).z;
    let _e220 = r0_;
    oC0_.x = vec4((1f / _e220.xxxx.w)).x;
    let _e230 = r0_;
    oC0_.y = vec4((1f / _e230.yyyy.w)).y;
    let _e240 = r0_;
    oC0_.z = vec4((1f / _e240.zzzz.w)).z;
    let _e250 = r1_;
    oC0_.w = _e250.yyyy.w;
    let _e256 = oC0_;
    return Output(_e256);
}
