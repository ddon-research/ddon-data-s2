struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e23 = vPos;
    let _e24 = (vec4<f32>(0.5f, 1f, 0f, 0f).xxxx + _e23);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    let _e31 = r0_;
    let _e34 = c[6];
    let _e35 = (_e31 * _e34);
    r0_.x = _e35.x;
    r0_.y = _e35.y;
    let _e42 = r0_;
    let _e47 = textureSample(t1_, s1_, _e42.xy);
    r0_ = _e47;
    let _e50 = v3_;
    let _e55 = textureSample(t0_, s0_, _e50.xy);
    r1_ = _e55;
    let _e58 = r1_;
    let _e62 = c[5];
    r0_.y = (_e58.wwww * _e62.wwww).y;
    let _e69 = r0_;
    let _e73 = c[1];
    r0_.y = (_e69.yyyy * _e73.xxxx).y;
    let _e80 = r0_;
    let _e83 = v1_;
    let _e86 = r0_;
    r0_.x = ((_e80.yyyy * _e83.wwww) + -(_e86.xxxx)).x;
    let _e95 = r0_;
    let _e98 = v1_;
    let _e102 = c[6];
    r0_.y = saturate(((_e95.yyyy * _e98.wwww) + _e102.zzzz)).y;
    let _e111 = r0_;
    let _e115 = c[4];
    r1_ = (_e111.yyyy + -(_e115.zzzz));
    let _e121 = r1_;
    if ((((_e121.x < 0f) || (_e121.y < 0f)) || (_e121.z < 0f)) || (_e121.w < 0f)) {
        discard;
    }
    let _e135 = r0_;
    let _e139 = c[6];
    r0_.x = (_e135.xxxx + -(_e139.zzzz)).x;
    let _e147 = r0_;
    r0_ = (_e147.xxxx + vec4<f32>(0.5f, 1f, 0f, 0f).yyyy);
    let _e158 = r0_;
    if ((((_e158.x < 0f) || (_e158.y < 0f)) || (_e158.z < 0f)) || (_e158.w < 0f)) {
        discard;
    }
    let _e172 = v0_;
    r0_.x = vec4((1f / _e172.yyyy.w)).x;
    let _e182 = r0_;
    let _e185 = v0_;
    r0_.x = (_e182.xxxx * _e185.xxxx).x;
    let _e192 = r0_;
    let _e194 = dpdx(_e192.xxxx);
    r0_.y = _e194.y;
    let _e199 = r0_;
    let _e201 = dpdy(_e199.xxxx);
    r0_.z = _e201.z;
    let _e206 = r0_;
    let _e210 = r0_;
    r0_.y = (abs(_e206.zzzz) + abs(_e210.yyyy)).y;
    let _e218 = r0_;
    let _e222 = c[4];
    let _e225 = r0_;
    r0_.x = ((_e218.yyyy * _e222.yyyy) + _e225.xxxx).x;
    let _e234 = c[2];
    let _e237 = v2_;
    let _e240 = (_e234.xxyz + -(_e237.xxyz));
    r0_.y = _e240.y;
    r0_.z = _e240.z;
    r0_.w = _e240.w;
    let _e249 = r0_;
    let _e252 = r0_;
    r0_.y = vec4(dot(_e249.yzww.xyz, _e252.yzww.xyz)).y;
    let _e262 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e262.yyyy.w))).y;
    let _e272 = r0_;
    r0_.y = vec4((1f / _e272.yyyy.w)).y;
    let _e282 = r0_;
    let _e286 = c[2];
    r0_.y = (_e282.yyyy * _e286.wwww).y;
    let _e293 = r0_;
    let _e297 = c[3];
    r0_.y = (_e293.yyyy * _e297.yyyy).y;
    let _e304 = r0_;
    let _e308 = c[3];
    let _e311 = r0_;
    r0_.x = ((_e304.xxxx * _e308.xxxx) + _e311.yyyy).x;
    let _e319 = r0_;
    let _e322 = r0_;
    oC0_.y = (_e319.xxxx * _e322.xxxx).y;
    let _e329 = r0_;
    oC0_.x = _e329.xxxx.x;
    let _e339 = vec4<f32>(0.5f, 1f, 0f, 0f).xyzy;
    oC0_.z = _e339.z;
    oC0_.w = _e339.w;
    let _e346 = oC0_;
    return Output(_e346);
}
