struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r0_.x = vec4(dot(_e11.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xyz)).x;
    let _e25 = r0_;
    let _e29 = c[1];
    r0_.x = (_e25.xxxx + -(_e29.wwww)).x;
    let _e38 = c[4];
    r1_.x = _e38.xxxx.x;
    let _e44 = r0_;
    let _e47 = r1_;
    let _e51 = c[3];
    r0_.y = select(_e51.wwww, _e47.xxxx, (_e44.xxxx >= vec4(0f))).y;
    let _e61 = r0_;
    let _e64 = r0_;
    r0_.y = (_e61.yyyy * _e64.xxxx).y;
    r0_.w = vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).wwww.w;
    let _e80 = r0_;
    let _e83 = r0_;
    let _e87 = c[2];
    r0_.z = select(-(_e87.zzzz), _e83.wwww, (_e80.xxxx >= vec4(0f))).z;
    let _e98 = r0_;
    let _e102 = c[2];
    let _e105 = r0_;
    r0_.x = select(_e105.wwww, _e102.wwww, (_e98.xxxx >= vec4(0f))).x;
    let _e115 = r0_;
    let _e118 = r0_;
    r1_.x = max(_e115.yyyy, _e118.zzzz).x;
    let _e125 = r0_;
    let _e128 = r1_;
    r2_.x = min(_e125.xxxx, _e128.xxxx).x;
    let _e135 = r2_;
    oC0_.w = abs(_e135.xxxx).w;
    let _e142 = v0_;
    let _e147 = textureSample(t1_, s1_, _e142.xy);
    r0_ = _e147;
    let _e150 = r0_;
    let _e152 = r0_;
    let _e153 = (_e150 * _e152);
    r0_.x = _e153.x;
    r0_.y = _e153.y;
    r0_.z = _e153.z;
    let _e162 = r0_;
    let _e165 = c[1];
    let _e166 = (_e162 * _e165);
    r0_.x = _e166.x;
    r0_.y = _e166.y;
    r0_.z = _e166.z;
    let _e175 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e175.xxxx.w))).x;
    let _e185 = r0_;
    oC0_.x = vec4((1f / _e185.xxxx.w)).x;
    let _e195 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e195.yyyy.w))).x;
    let _e205 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e205.zzzz.w))).y;
    let _e215 = r0_;
    oC0_.z = vec4((1f / _e215.yyyy.w)).z;
    let _e225 = r0_;
    oC0_.y = vec4((1f / _e225.xxxx.w)).y;
    let _e235 = oC0_;
    return Output(_e235);
}
