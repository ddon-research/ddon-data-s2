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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e23 = vPos;
    let _e24 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e23);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    let _e31 = r0_;
    let _e34 = c[6];
    let _e36 = (_e31 * _e34.zwzw);
    r0_.x = _e36.x;
    r0_.y = _e36.y;
    let _e43 = v3_;
    let _e48 = textureSample(t0_, s0_, _e43.xy);
    r1_ = _e48;
    let _e51 = r1_;
    let _e53 = r1_;
    let _e54 = (_e51 * _e53);
    r1_.x = _e54.x;
    r1_.y = _e54.y;
    r1_.z = _e54.z;
    let _e63 = r1_;
    let _e65 = v0_;
    r1_ = (_e63 * _e65);
    let _e69 = v1_;
    r0_.z = vec4((1f / _e69.wwww.w)).z;
    let _e79 = r0_;
    r0_.z = (_e79.zzzz * vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx).z;
    let _e92 = r0_;
    let _e97 = textureSample(t1_, s1_, _e92.xy);
    r2_ = _e97;
    let _e100 = r2_;
    r0_.x = vec4(dot(_e100.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e115 = r0_;
    let _e119 = c[3];
    r0_.x = (_e115.xxxx + _e119.zzzz).x;
    let _e126 = r0_;
    r0_.x = vec4((1f / _e126.xxxx.w)).x;
    let _e137 = c[4];
    let _e140 = r0_;
    let _e143 = r0_;
    r0_.x = ((_e137.zzzz * _e140.xxxx) + -(_e143.zzzz)).x;
    let _e152 = r1_;
    let _e155 = r0_;
    let _e159 = v2_;
    r0_.y = ((_e152.wwww * -(_e155.zzzz)) + _e159.zzzz).y;
    let _e167 = r1_;
    let _e170 = r0_;
    let _e173 = v2_;
    r0_.z = ((_e167.wwww * _e170.zzzz) + _e173.zzzz).z;
    let _e181 = r0_;
    let _e184 = r0_;
    r1_.w = min(_e181.xxxx, _e184.zzzz).w;
    let _e191 = r1_;
    let _e194 = r0_;
    r2_.x = max(_e191.wwww, _e194.yyyy).x;
    let _e201 = r0_;
    let _e205 = r2_;
    r0_.x = (-(_e201.yyyy) + _e205.xxxx).x;
    let _e212 = r0_;
    let _e215 = v1_;
    r0_.x = saturate((_e212.xxxx * _e215.wwww)).x;
    let _e223 = r0_;
    let _e226 = v0_;
    r0_.y = (_e223.xxxx * _e226.wwww).y;
    let _e233 = v0_;
    let _e236 = r0_;
    let _e241 = c[7];
    r0_.x = ((_e233.wwww * -(_e236.xxxx)) + _e241.xxxx).x;
    let _e249 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e249.xxxx >= vec4(0f)));
    let _e269 = r2_;
    if ((((_e269.x < 0f) || (_e269.y < 0f)) || (_e269.z < 0f)) || (_e269.w < 0f)) {
        discard;
    }
    let _e283 = r1_;
    let _e287 = c[5];
    let _e289 = (_e283.xyyz * _e287.xxxx);
    r0_.x = _e289.x;
    r0_.z = _e289.z;
    r0_.w = _e289.w;
    let _e298 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e298.xxxx.w))).x;
    let _e308 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e308.zzzz.w))).z;
    let _e318 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e318.wwww.w))).w;
    let _e328 = r0_;
    oC0_.x = vec4((1f / _e328.xxxx.w)).x;
    let _e338 = r0_;
    oC0_.y = vec4((1f / _e338.zzzz.w)).y;
    let _e348 = r0_;
    oC0_.z = vec4((1f / _e348.wwww.w)).z;
    let _e358 = r0_;
    oC0_.w = _e358.yyyy.w;
    let _e364 = oC0_;
    return Output(_e364);
}
