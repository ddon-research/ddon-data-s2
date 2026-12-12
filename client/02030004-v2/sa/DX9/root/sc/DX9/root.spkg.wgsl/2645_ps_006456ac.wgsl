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
    let _e22 = (vec4<f32>(0.5f, 2f, -1.5f, -5.77078f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = v2_;
    let _e34 = textureSample(t0_, s0_, _e29.xy);
    r1_ = _e34;
    let _e37 = r1_;
    let _e52 = ((_e37.xyxy * vec4<f32>(0.5f, 2f, -1.5f, -5.77078f).yyyy) + vec4<f32>(0.5f, 2f, -1.5f, -5.77078f).zzzz);
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e59 = r0_;
    let _e61 = v1_;
    let _e63 = (_e59 * _e61.wwww);
    r0_.z = _e63.z;
    r0_.w = _e63.w;
    let _e70 = r0_;
    let _e73 = c[1];
    let _e76 = r0_;
    let _e79 = ((_e70 * _e73.zwzw) + _e76.zwzw);
    r0_.x = _e79.x;
    r0_.y = _e79.y;
    let _e86 = r0_;
    let _e89 = c[3];
    let _e90 = max(_e86, _e89);
    r1_.x = _e90.x;
    r1_.y = _e90.y;
    let _e98 = c[3];
    let _e101 = r1_;
    let _e102 = min(_e98.zwzw, _e101);
    r0_.x = _e102.x;
    r0_.y = _e102.y;
    let _e109 = r0_;
    let _e114 = textureSample(t1_, s1_, _e109.xy);
    r0_ = _e114;
    let _e117 = r0_;
    let _e119 = r0_;
    let _e120 = (_e117 * _e119);
    r0_.x = _e120.x;
    r0_.y = _e120.y;
    r0_.z = _e120.z;
    let _e129 = r0_;
    let _e131 = v0_;
    let _e132 = (_e129 * _e131);
    r0_.x = _e132.x;
    r0_.y = _e132.y;
    r0_.z = _e132.z;
    let _e141 = v0_;
    let _e144 = r1_;
    let _e148 = c[4];
    r0_.w = ((_e141.wwww * _e144.wwww) + -(_e148.xxxx)).w;
    let _e158 = c[4];
    let _e163 = c[4];
    r1_.x = (-(_e158.xxxx) + _e163.yyyy).x;
    let _e170 = r1_;
    r1_.x = vec4((1f / _e170.xxxx.w)).x;
    let _e180 = r0_;
    let _e183 = r1_;
    r0_.w = saturate((_e180.wwww * _e183.xxxx)).w;
    let _e191 = r0_;
    let _e195 = c[4];
    r0_.w = (_e191.wwww * _e195.zzzz).w;
    let _e202 = r0_;
    r0_.w = (_e202.wwww * vec4<f32>(0.5f, 2f, -1.5f, -5.77078f).wwww).w;
    let _e215 = r0_;
    r0_.w = vec4(exp2(_e215.wwww.w)).w;
    let _e224 = r0_;
    r0_.w = (-(_e224.wwww) + vec4<f32>(1f, -1f, -0f, 0f).xxxx).w;
    let _e238 = r0_;
    let _e243 = c[2];
    r1_.x = (-(_e238.wwww) + _e243.xxxx).x;
    let _e250 = r1_;
    r1_ = select(vec4<f32>(1f, -1f, -0f, 0f).zzzz, vec4<f32>(1f, -1f, -0f, 0f).yyyy, (_e250.xxxx >= vec4(0f)));
    let _e270 = r1_;
    if ((((_e270.x < 0f) || (_e270.y < 0f)) || (_e270.z < 0f)) || (_e270.w < 0f)) {
        discard;
    }
    let _e284 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e284.xxxx.w))).x;
    let _e294 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e294.yyyy.w))).y;
    let _e304 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e304.zzzz.w))).z;
    let _e314 = r0_;
    oC0_.x = vec4((1f / _e314.xxxx.w)).x;
    let _e324 = r0_;
    oC0_.y = vec4((1f / _e324.yyyy.w)).y;
    let _e334 = r0_;
    oC0_.z = vec4((1f / _e334.zzzz.w)).z;
    let _e344 = r0_;
    oC0_.w = _e344.wwww.w;
    let _e350 = oC0_;
    return Output(_e350);
}
