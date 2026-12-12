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
var<private> r2_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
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
    let _e107 = c[3];
    r1_ = _e107;
    let _e110 = r0_;
    let _e112 = r1_;
    let _e115 = c[4];
    r0_ = ((_e110 * _e112) + _e115);
    let _e120 = r0_;
    r1_.x = vec4(dot(_e120.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e135 = c[5];
    let _e137 = r1_;
    let _e140 = r0_;
    r2_ = mix(_e140, _e137.xxxx, _e135);
    let _e144 = v1_;
    let _e145 = _e144.zwzw;
    let _e150 = textureSample(t1_, s1_, _e145.xy);
    r0_ = _e150;
    let _e153 = r0_;
    let _e156 = r2_;
    r0_.y = (_e153.xxxx * _e156.wwww).y;
    let _e163 = r2_;
    let _e166 = r0_;
    let _e171 = c[1];
    r0_.x = ((_e163.wwww * -(_e166.xxxx)) + _e171.xxxx).x;
    let _e179 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e179.xxxx >= vec4(0f)));
    let _e199 = r1_;
    if ((((_e199.x < 0f) || (_e199.y < 0f)) || (_e199.z < 0f)) || (_e199.w < 0f)) {
        discard;
    }
    let _e213 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e213.xxxx.w))).x;
    let _e223 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e223.yyyy.w))).z;
    let _e233 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e233.zzzz.w))).w;
    let _e243 = r0_;
    oC0_.x = vec4((1f / _e243.xxxx.w)).x;
    let _e253 = r0_;
    oC0_.y = vec4((1f / _e253.zzzz.w)).y;
    let _e263 = r0_;
    oC0_.z = vec4((1f / _e263.wwww.w)).z;
    let _e273 = r0_;
    oC0_.w = _e273.yyyy.w;
    let _e279 = oC0_;
    return Output(_e279);
}
