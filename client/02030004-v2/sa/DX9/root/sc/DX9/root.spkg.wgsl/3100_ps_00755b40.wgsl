struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = v1_;
    let _e26 = _e25.zwzw;
    let _e31 = textureSample(t1_, s1_, _e26.xy);
    r1_ = _e31;
    let _e34 = r1_;
    let _e36 = r1_;
    let _e37 = (_e34 * _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    r1_.z = _e37.z;
    let _e46 = r0_;
    let _e48 = v0_;
    r0_ = (_e46 * _e48);
    let _e52 = r0_;
    let _e54 = r1_;
    r0_ = (_e52 * _e54);
    let _e59 = c[2];
    r1_ = _e59;
    let _e62 = r0_;
    let _e64 = r1_;
    let _e67 = c[3];
    r0_ = ((_e62 * _e64) + _e67);
    let _e72 = v1_;
    let _e73 = _e72.zwzw;
    let _e78 = textureSample(t2_, s2_, _e73.xy);
    r1_ = _e78;
    let _e81 = r0_;
    let _e84 = r1_;
    r1_.y = (_e81.wwww * _e84.xxxx).y;
    let _e91 = r0_;
    let _e94 = r1_;
    let _e99 = c[1];
    r0_.w = ((_e91.wwww * -(_e94.xxxx)) + _e99.xxxx).w;
    let _e107 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e107.wwww >= vec4(0f)));
    let _e127 = r2_;
    if ((((_e127.x < 0f) || (_e127.y < 0f)) || (_e127.z < 0f)) || (_e127.w < 0f)) {
        discard;
    }
    let _e141 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e141.xxxx.w))).x;
    let _e151 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e151.yyyy.w))).y;
    let _e161 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e161.zzzz.w))).z;
    let _e171 = r0_;
    oC0_.x = vec4((1f / _e171.xxxx.w)).x;
    let _e181 = r0_;
    oC0_.y = vec4((1f / _e181.yyyy.w)).y;
    let _e191 = r0_;
    oC0_.z = vec4((1f / _e191.zzzz.w)).z;
    let _e201 = r1_;
    oC0_.w = _e201.yyyy.w;
    let _e207 = oC0_;
    return Output(_e207);
}
