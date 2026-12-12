struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o4_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e20 = ((_e5.xyxw * vec4<f32>(-1f, 1f, 0f, 0f).yyzw) + vec4<f32>(-1f, 1f, 0f, 0f).zzyw);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r0_.z = _e20.z;
    let _e29 = r0_;
    let _e32 = c[8];
    o4_.x = vec4(dot(_e29.xyz, _e32.xyww.xyz)).x;
    let _e42 = r0_;
    let _e45 = c[9];
    o4_.y = vec4(dot(_e42.xyz, _e45.xyww.xyz)).y;
    let _e58 = vec4<f32>(-1f, 1f, 0f, 0f);
    r0_.x = _e58.x;
    r0_.y = _e58.y;
    let _e65 = r0_;
    let _e69 = c[6];
    r1_ = (_e65.xyyy * _e69);
    let _e73 = v0_;
    r2_ = ((_e73.xyzx * vec4<f32>(-1f, 1f, 0f, 0f).yyyz) + vec4<f32>(-1f, 1f, 0f, 0f).zzzy);
    let _e91 = r1_;
    let _e93 = r2_;
    r1_.y = vec4(dot(_e91, _e93)).y;
    let _e100 = r1_;
    let _e104 = c[2];
    r3_ = (_e100.yyyy * _e104);
    let _e108 = r0_;
    let _e112 = c[5];
    r4_ = (_e108.xyyy * _e112);
    let _e116 = r4_;
    let _e118 = r2_;
    r1_.x = vec4(dot(_e116, _e118)).x;
    let _e125 = r1_;
    let _e129 = c[1];
    let _e131 = r3_;
    r3_ = ((_e125.xxxx * _e129) + _e131);
    let _e136 = r0_;
    let _e140 = c[7];
    r0_ = (_e136.xyyy * _e140);
    let _e144 = r0_;
    let _e146 = r2_;
    r1_.z = vec4(dot(_e144, _e146)).z;
    let _e153 = r1_;
    let _e157 = c[3];
    let _e159 = r3_;
    r0_ = ((_e153.zzzz * _e157) + _e159);
    let _e164 = r1_;
    o3_.x = _e164.x;
    o3_.y = _e164.y;
    o3_.z = _e164.z;
    let _e173 = r0_;
    let _e176 = c[4];
    r0_ = (_e173 + _e176);
    let _e181 = c[11];
    let _e184 = r0_;
    let _e188 = r0_;
    o0_.x = ((_e181.xxxx * -(_e184.wwww)) + _e188.xxxx).x;
    let _e197 = c[11];
    let _e200 = r0_;
    let _e203 = r0_;
    o0_.y = ((_e197.yyyy * _e200.wwww) + _e203.yyyy).y;
    let _e211 = r0_;
    let _e215 = c[10];
    o0_.z = (_e211.zzzz + _e215.zzzz).z;
    let _e222 = r0_;
    o0_.w = _e222.wwww.w;
    let _e228 = r0_;
    let _e229 = _e228.zwzw;
    o1_.x = _e229.x;
    o1_.y = _e229.y;
    o2_ = vec4<f32>(-1f, 1f, 0f, 0f).zzzy;
    o3_.w = vec4<f32>(-1f, 1f, 0f, 0f).zzzz.w;
    let _e252 = v1_;
    let _e253 = _e252.xyxy;
    o4_.z = _e253.z;
    o4_.w = _e253.w;
    let _e260 = o0_;
    let _e262 = o1_;
    let _e264 = o2_;
    let _e266 = o3_;
    let _e268 = o4_;
    return Output(_e260, _e262, _e264, _e266, _e268);
}
