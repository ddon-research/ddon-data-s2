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
    let _e34 = c[3];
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
    let _e61 = v1_;
    r0_.y = (_e58.wwww * _e61.wwww).y;
    let _e68 = r0_;
    let _e72 = c[2];
    r0_.y = (_e68.yyyy * _e72.wwww).y;
    let _e79 = r0_;
    let _e83 = c[1];
    let _e86 = r0_;
    r0_.x = ((_e79.yyyy * _e83.xxxx) + -(_e86.xxxx)).x;
    let _e96 = c[3];
    r0_.z = _e96.zzzz.z;
    let _e102 = r0_;
    let _e106 = c[1];
    let _e109 = r0_;
    r0_.y = saturate(((_e102.yyyy * _e106.xxxx) + _e109.zzzz)).y;
    let _e118 = r0_;
    let _e122 = c[4];
    r1_ = (_e118.yyyy + -(_e122.zzzz));
    let _e128 = r1_;
    if ((((_e128.x < 0f) || (_e128.y < 0f)) || (_e128.z < 0f)) || (_e128.w < 0f)) {
        discard;
    }
    let _e142 = r0_;
    let _e146 = c[3];
    r0_.x = (_e142.xxxx + -(_e146.zzzz)).x;
    let _e154 = r0_;
    r0_ = (_e154.xxxx + vec4<f32>(0.5f, 1f, 0f, 0f).yyyy);
    let _e165 = r0_;
    if ((((_e165.x < 0f) || (_e165.y < 0f)) || (_e165.z < 0f)) || (_e165.w < 0f)) {
        discard;
    }
    let _e179 = v0_;
    r0_.x = vec4((1f / _e179.yyyy.w)).x;
    let _e189 = r0_;
    let _e192 = v0_;
    r0_.x = (_e189.xxxx * _e192.xxxx).x;
    let _e199 = r0_;
    let _e201 = dpdx(_e199.xxxx);
    r0_.y = _e201.y;
    let _e206 = r0_;
    let _e208 = dpdy(_e206.xxxx);
    r0_.z = _e208.z;
    let _e213 = r0_;
    let _e217 = r0_;
    r0_.y = (abs(_e213.zzzz) + abs(_e217.yyyy)).y;
    let _e225 = r0_;
    let _e229 = c[4];
    let _e232 = r0_;
    r0_.x = ((_e225.yyyy * _e229.yyyy) + _e232.xxxx).x;
    let _e241 = c[5];
    let _e244 = v2_;
    let _e247 = (_e241.xxyz + -(_e244.xxyz));
    r0_.y = _e247.y;
    r0_.z = _e247.z;
    r0_.w = _e247.w;
    let _e256 = r0_;
    let _e259 = r0_;
    r0_.y = vec4(dot(_e256.yzww.xyz, _e259.yzww.xyz)).y;
    let _e269 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e269.yyyy.w))).y;
    let _e279 = r0_;
    r0_.y = vec4((1f / _e279.yyyy.w)).y;
    let _e289 = r0_;
    let _e293 = c[5];
    r0_.y = (_e289.yyyy * _e293.wwww).y;
    let _e300 = r0_;
    let _e304 = c[6];
    r0_.y = (_e300.yyyy * _e304.yyyy).y;
    let _e311 = r0_;
    let _e315 = c[6];
    let _e318 = r0_;
    r0_.x = ((_e311.xxxx * _e315.xxxx) + _e318.yyyy).x;
    let _e326 = r0_;
    let _e329 = r0_;
    oC0_.y = (_e326.xxxx * _e329.xxxx).y;
    let _e336 = r0_;
    oC0_.x = _e336.xxxx.x;
    let _e346 = vec4<f32>(0.5f, 1f, 0f, 0f).xyzy;
    oC0_.z = _e346.z;
    oC0_.w = _e346.w;
    let _e353 = oC0_;
    return Output(_e353);
}
