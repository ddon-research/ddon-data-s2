struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> v5_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @location(7) in_v5_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    v5_ = in_v5_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e27 = vPos;
    let _e28 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e27);
    r0_.x = _e28.x;
    r0_.y = _e28.y;
    let _e35 = r0_;
    let _e38 = c[6];
    let _e40 = (_e35 * _e38.zwzw);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    let _e47 = v5_;
    let _e52 = textureSample(t0_, s0_, _e47.xy);
    r1_ = _e52;
    let _e55 = r1_;
    let _e57 = r1_;
    let _e58 = (_e55 * _e57);
    r1_.x = _e58.x;
    r1_.y = _e58.y;
    r1_.z = _e58.z;
    let _e67 = r1_;
    let _e69 = v0_;
    r1_ = (_e67 * _e69);
    let _e73 = v3_;
    r0_.z = vec4((1f / _e73.wwww.w)).z;
    let _e83 = r0_;
    r0_.z = (_e83.zzzz * vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx).z;
    let _e96 = r0_;
    let _e101 = textureSample(t1_, s1_, _e96.xy);
    r2_ = _e101;
    let _e104 = r2_;
    r0_.x = vec4(dot(_e104.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e119 = r0_;
    let _e123 = c[3];
    r0_.x = (_e119.xxxx + _e123.zzzz).x;
    let _e130 = r0_;
    r0_.x = vec4((1f / _e130.xxxx.w)).x;
    let _e141 = c[4];
    let _e144 = r0_;
    let _e147 = r0_;
    r0_.x = ((_e141.zzzz * _e144.xxxx) + -(_e147.zzzz)).x;
    let _e156 = r1_;
    let _e159 = r0_;
    let _e163 = v4_;
    r0_.y = ((_e156.wwww * -(_e159.zzzz)) + _e163.zzzz).y;
    let _e171 = r1_;
    let _e174 = r0_;
    let _e177 = v4_;
    r0_.z = ((_e171.wwww * _e174.zzzz) + _e177.zzzz).z;
    let _e185 = r0_;
    let _e188 = r0_;
    r1_.w = min(_e185.xxxx, _e188.zzzz).w;
    let _e195 = r1_;
    let _e198 = r0_;
    r2_.x = max(_e195.wwww, _e198.yyyy).x;
    let _e205 = r0_;
    let _e209 = r2_;
    r0_.x = (-(_e205.yyyy) + _e209.xxxx).x;
    let _e216 = r0_;
    let _e219 = v3_;
    r0_.x = saturate((_e216.xxxx * _e219.wwww)).x;
    let _e227 = r0_;
    let _e230 = v0_;
    r0_.y = (_e227.xxxx * _e230.wwww).y;
    let _e237 = v0_;
    let _e240 = r0_;
    let _e245 = c[7];
    r0_.x = ((_e237.wwww * -(_e240.xxxx)) + _e245.xxxx).x;
    let _e253 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e253.xxxx >= vec4(0f)));
    let _e273 = r2_;
    if ((((_e273.x < 0f) || (_e273.y < 0f)) || (_e273.z < 0f)) || (_e273.w < 0f)) {
        discard;
    }
    let _e287 = v2_;
    let _e295 = min(_e287.xyyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.x = _e295.x;
    r0_.z = _e295.z;
    r0_.w = _e295.w;
    let _e304 = r1_;
    let _e307 = r0_;
    let _e309 = v1_;
    let _e312 = ((_e304.xyyz * _e307) + _e309.xyyz);
    r0_.x = _e312.x;
    r0_.z = _e312.z;
    r0_.w = _e312.w;
    let _e321 = r0_;
    let _e324 = c[5];
    let _e326 = (_e321 * _e324.xxxx);
    r0_.x = _e326.x;
    r0_.z = _e326.z;
    r0_.w = _e326.w;
    let _e335 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e335.xxxx.w))).x;
    let _e345 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e345.zzzz.w))).z;
    let _e355 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e355.wwww.w))).w;
    let _e365 = r0_;
    oC0_.x = vec4((1f / _e365.xxxx.w)).x;
    let _e375 = r0_;
    oC0_.y = vec4((1f / _e375.zzzz.w)).y;
    let _e385 = r0_;
    oC0_.z = vec4((1f / _e385.wwww.w)).z;
    let _e395 = r0_;
    oC0_.w = _e395.yyyy.w;
    let _e401 = oC0_;
    return Output(_e401);
}
