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
    let _e102 = v0_;
    r0_ = (_e100 * _e102);
    let _e106 = v1_;
    let _e107 = _e106.zwzw;
    let _e112 = textureSample(t1_, s1_, _e107.xy);
    r1_ = _e112;
    let _e115 = r0_;
    let _e118 = r1_;
    r1_.y = (_e115.wwww * _e118.xxxx).y;
    let _e125 = r0_;
    let _e128 = r1_;
    let _e133 = c[1];
    r0_.w = ((_e125.wwww * -(_e128.xxxx)) + _e133.xxxx).w;
    let _e141 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e141.wwww >= vec4(0f)));
    let _e161 = r2_;
    if ((((_e161.x < 0f) || (_e161.y < 0f)) || (_e161.z < 0f)) || (_e161.w < 0f)) {
        discard;
    }
    let _e175 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e175.xxxx.w))).x;
    let _e185 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e185.yyyy.w))).y;
    let _e195 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e195.zzzz.w))).z;
    let _e205 = r0_;
    oC0_.x = vec4((1f / _e205.xxxx.w)).x;
    let _e215 = r0_;
    oC0_.y = vec4((1f / _e215.yyyy.w)).y;
    let _e225 = r0_;
    oC0_.z = vec4((1f / _e225.zzzz.w)).z;
    let _e235 = r1_;
    oC0_.w = _e235.yyyy.w;
    let _e241 = oC0_;
    return Output(_e241);
}
