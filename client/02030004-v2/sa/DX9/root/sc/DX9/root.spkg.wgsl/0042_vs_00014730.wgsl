struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o3_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e21 = ((_e7 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e21.x;
    r0_.y = _e21.y;
    r0_.z = _e21.z;
    let _e30 = r0_;
    let _e37 = _e30.xyz;
    let _e41 = (_e30 * vec4(inverseSqrt(dot(_e37, _e37))));
    r1_.x = _e41.x;
    r1_.y = _e41.y;
    r1_.z = _e41.z;
    let _e50 = r1_;
    let _e57 = (_e50 * vec4<f32>(2f, -1f, 1f, 0f).zyyw);
    r0_.x = _e57.x;
    r0_.y = _e57.y;
    r0_.z = _e57.z;
    let _e67 = c[5];
    let _e69 = r0_;
    r1_.x = vec4(dot(_e67.xyz, _e69.xyz)).x;
    let _e79 = c[6];
    let _e81 = r0_;
    r1_.y = vec4(dot(_e79.xyz, _e81.xyz)).y;
    let _e91 = c[7];
    let _e93 = r0_;
    r1_.z = vec4(dot(_e91.xyz, _e93.xyz)).z;
    let _e102 = r1_;
    let _e104 = r1_;
    r0_.x = vec4(dot(_e102.xyz, _e104.xyz)).x;
    let _e113 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e113.xxxx.w))).x;
    let _e123 = r0_;
    let _e126 = r1_;
    let _e127 = (_e123.xxxx * _e126);
    o3_.x = _e127.x;
    o3_.y = _e127.y;
    o3_.z = _e127.z;
    let _e136 = v2_;
    let _e151 = ((_e136.xyxw * vec4<f32>(2f, -1f, 1f, 0f).zzww) + vec4<f32>(2f, -1f, 1f, 0f).wwzw);
    r0_.x = _e151.x;
    r0_.y = _e151.y;
    r0_.z = _e151.z;
    let _e160 = r0_;
    let _e163 = c[8];
    o5_.x = vec4(dot(_e160.xyz, _e163.xyww.xyz)).x;
    let _e173 = r0_;
    let _e176 = c[9];
    o5_.y = vec4(dot(_e173.xyz, _e176.xyww.xyz)).y;
    let _e189 = vec4<f32>(2f, -1f, 1f, 0f);
    r0_.y = _e189.y;
    r0_.z = _e189.z;
    let _e196 = r0_;
    let _e200 = c[6];
    r1_ = (_e196.yzzz * _e200);
    let _e204 = v0_;
    r2_ = ((_e204.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e222 = r1_;
    let _e224 = r2_;
    r1_.y = vec4(dot(_e222, _e224)).y;
    let _e231 = r1_;
    let _e235 = c[2];
    r3_ = (_e231.yyyy * _e235);
    let _e239 = r0_;
    let _e243 = c[5];
    r4_ = (_e239.yzzz * _e243);
    let _e247 = r4_;
    let _e249 = r2_;
    r1_.x = vec4(dot(_e247, _e249)).x;
    let _e256 = r1_;
    let _e260 = c[1];
    let _e262 = r3_;
    r3_ = ((_e256.xxxx * _e260) + _e262);
    let _e267 = r0_;
    let _e271 = c[7];
    r0_ = (_e267.yzzz * _e271);
    let _e275 = r0_;
    let _e277 = r2_;
    r1_.z = vec4(dot(_e275, _e277)).z;
    let _e284 = r1_;
    let _e288 = c[3];
    let _e290 = r3_;
    r0_ = ((_e284.zzzz * _e288) + _e290);
    let _e295 = r1_;
    o4_.x = _e295.x;
    o4_.y = _e295.y;
    o4_.z = _e295.z;
    let _e304 = r0_;
    let _e307 = c[4];
    r0_ = (_e304 + _e307);
    let _e312 = c[10];
    let _e315 = r0_;
    let _e319 = r0_;
    o0_.x = ((_e312.xxxx * -(_e315.wwww)) + _e319.xxxx).x;
    let _e328 = c[10];
    let _e331 = r0_;
    let _e334 = r0_;
    o0_.y = ((_e328.yyyy * _e331.wwww) + _e334.yyyy).y;
    let _e342 = r0_;
    o0_.z = _e342.z;
    o0_.w = _e342.w;
    let _e349 = r0_;
    let _e350 = _e349.zwzw;
    o1_.x = _e350.x;
    o1_.y = _e350.y;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    o3_.w = vec4<f32>(2f, -1f, 1f, 0f).zzzz.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e382 = v2_;
    let _e383 = _e382.xyxy;
    o5_.z = _e383.z;
    o5_.w = _e383.w;
    let _e390 = o0_;
    let _e392 = o1_;
    let _e394 = o2_;
    let _e396 = o3_;
    let _e398 = o4_;
    let _e400 = o5_;
    return Output(_e390, _e392, _e394, _e396, _e398, _e400);
}
