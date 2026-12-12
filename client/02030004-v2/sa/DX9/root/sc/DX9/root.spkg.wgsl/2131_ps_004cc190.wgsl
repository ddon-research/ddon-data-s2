struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    let _e13 = r0_;
    let _e14 = (_e11 * _e13);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    r0_.z = _e14.z;
    let _e23 = r0_;
    oC0_.w = _e23.wwww.w;
    let _e29 = r0_;
    let _e33 = c[2];
    let _e34 = (_e29.yyyy * _e33);
    r1_.x = _e34.x;
    r1_.y = _e34.y;
    r1_.z = _e34.z;
    let _e43 = r0_;
    let _e47 = c[1];
    let _e49 = r1_;
    let _e51 = ((_e43.xxxx * _e47) + _e49);
    r1_.x = _e51.x;
    r1_.y = _e51.y;
    r1_.z = _e51.z;
    let _e60 = r0_;
    let _e64 = c[3];
    let _e66 = r1_;
    let _e68 = ((_e60.zzzz * _e64) + _e66);
    r1_.x = _e68.x;
    r1_.y = _e68.y;
    r1_.z = _e68.z;
    let _e77 = r1_;
    let _e80 = c[4];
    let _e81 = (_e77 + _e80);
    r1_.x = _e81.x;
    r1_.y = _e81.y;
    r1_.z = _e81.z;
    let _e91 = c[5];
    let _e94 = r1_;
    let _e96 = r0_;
    let _e97 = mix(_e96, _e94, _e91.wwww);
    r2_.x = _e97.x;
    r2_.y = _e97.y;
    r2_.z = _e97.z;
    let _e106 = r2_;
    let _e113 = max(_e106, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r0_.x = _e113.x;
    r0_.y = _e113.y;
    r0_.z = _e113.z;
    let _e122 = r0_;
    r1_.x = vec4(log2(abs(_e122.xxxx.w))).x;
    let _e132 = r0_;
    r1_.y = vec4(log2(abs(_e132.yyyy.w))).y;
    let _e142 = r0_;
    r1_.z = vec4(log2(abs(_e142.zzzz.w))).z;
    let _e152 = r1_;
    let _e155 = c[6];
    let _e156 = (_e152 * _e155);
    r0_.x = _e156.x;
    r0_.y = _e156.y;
    r0_.z = _e156.z;
    let _e165 = r0_;
    r0_.x = vec4(exp2(_e165.xxxx.w)).x;
    let _e174 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e174.xxxx.w))).x;
    let _e184 = r0_;
    oC0_.x = vec4((1f / _e184.xxxx.w)).x;
    let _e194 = r0_;
    r0_.x = vec4(exp2(_e194.yyyy.w)).x;
    let _e203 = r0_;
    r0_.y = vec4(exp2(_e203.zzzz.w)).y;
    let _e212 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e212.yyyy.w))).y;
    let _e222 = r0_;
    oC0_.z = vec4((1f / _e222.yyyy.w)).z;
    let _e232 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e232.xxxx.w))).x;
    let _e242 = r0_;
    oC0_.y = vec4((1f / _e242.xxxx.w)).y;
    let _e252 = oC0_;
    return Output(_e252);
}
