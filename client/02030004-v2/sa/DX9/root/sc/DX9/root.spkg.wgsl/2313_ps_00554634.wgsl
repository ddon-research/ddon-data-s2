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
    let _e102 = r0_;
    let _e103 = (_e100 * _e102);
    r0_.x = _e103.x;
    r0_.y = _e103.y;
    r0_.z = _e103.z;
    let _e112 = r0_;
    let _e114 = v0_;
    r0_ = (_e112 * _e114);
    let _e119 = c[3];
    r1_ = _e119;
    let _e122 = r0_;
    let _e124 = r1_;
    let _e127 = c[4];
    r0_ = ((_e122 * _e124) + _e127);
    let _e132 = v1_;
    let _e133 = _e132.zwzw;
    let _e138 = textureSample(t1_, s1_, _e133.xy);
    r1_ = _e138;
    let _e141 = r0_;
    let _e144 = r1_;
    r1_.y = (_e141.wwww * _e144.xxxx).y;
    let _e151 = r0_;
    let _e154 = r1_;
    let _e159 = c[1];
    r0_.w = ((_e151.wwww * -(_e154.xxxx)) + _e159.xxxx).w;
    let _e167 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e167.wwww >= vec4(0f)));
    let _e187 = r2_;
    if ((((_e187.x < 0f) || (_e187.y < 0f)) || (_e187.z < 0f)) || (_e187.w < 0f)) {
        discard;
    }
    let _e201 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e201.xxxx.w))).x;
    let _e211 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e211.yyyy.w))).y;
    let _e221 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e221.zzzz.w))).z;
    let _e231 = r0_;
    oC0_.x = vec4((1f / _e231.xxxx.w)).x;
    let _e241 = r0_;
    oC0_.y = vec4((1f / _e241.yyyy.w)).y;
    let _e251 = r0_;
    oC0_.z = vec4((1f / _e251.zzzz.w)).z;
    let _e261 = r1_;
    oC0_.w = _e261.yyyy.w;
    let _e267 = oC0_;
    return Output(_e267);
}
