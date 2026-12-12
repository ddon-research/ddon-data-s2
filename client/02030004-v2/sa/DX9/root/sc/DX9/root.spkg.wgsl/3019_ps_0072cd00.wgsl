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
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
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
    let _e25 = r0_;
    let _e27 = v0_;
    r1_ = (_e25 * _e27);
    let _e31 = v0_;
    let _e34 = r0_;
    let _e39 = c[2];
    r0_.x = ((_e31.wwww * -(_e34.wwww)) + _e39.xxxx).x;
    let _e47 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e47.xxxx >= vec4(0f)));
    let _e67 = r0_;
    if ((((_e67.x < 0f) || (_e67.y < 0f)) || (_e67.z < 0f)) || (_e67.w < 0f)) {
        discard;
    }
    let _e81 = r1_;
    let _e84 = c[1];
    let _e86 = (_e81 * _e84.wwww);
    r0_.x = _e86.x;
    r0_.y = _e86.y;
    r0_.z = _e86.z;
    let _e95 = r1_;
    let _e98 = r0_;
    let _e99 = (_e95.wwww * _e98);
    r0_.x = _e99.x;
    r0_.y = _e99.y;
    r0_.z = _e99.z;
    let _e108 = r0_;
    let _e111 = c[1];
    let _e113 = (_e108 * _e111.xxxx);
    r0_.x = _e113.x;
    r0_.y = _e113.y;
    r0_.z = _e113.z;
    let _e122 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e122.xxxx.w))).x;
    let _e132 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e132.yyyy.w))).y;
    let _e142 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e142.zzzz.w))).z;
    let _e152 = r0_;
    oC0_.x = vec4((1f / _e152.xxxx.w)).x;
    let _e162 = r0_;
    oC0_.y = vec4((1f / _e162.yyyy.w)).y;
    let _e172 = r0_;
    oC0_.z = vec4((1f / _e172.zzzz.w)).z;
    let _e182 = r1_;
    oC0_.w = _e182.wwww.w;
    let _e188 = oC0_;
    return Output(_e188);
}
