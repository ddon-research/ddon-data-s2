struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
    @location(7) out_6_6_: vec4<f32>,
    @location(8) out_6_7_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o7_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e7 = v0_;
    let _e11 = c[2];
    let _e12 = mix(_e11, _e7.zwzw, _e4.zzzz);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    let _e19 = r0_;
    let _e22 = c[3];
    let _e23 = max(_e19, _e22);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    let _e30 = r0_;
    let _e33 = c[3];
    let _e35 = min(_e30, _e33.zwzw);
    o1_.x = _e35.x;
    o1_.y = _e35.y;
    let _e43 = c[2];
    r0_.z = _e43.z;
    r0_.w = _e43.w;
    let _e50 = r0_;
    let _e58 = r0_;
    r1_ = ((_e50.wwww * vec4<f32>(0.09090909f, 0.18181819f, 0.27272728f, 0.36363637f)) + _e58.zzzz);
    let _e64 = r1_;
    let _e67 = v0_;
    let _e71 = c[2];
    r2_ = mix(_e71.xyxy, _e67.zwzw, _e64.xxyy);
    let _e76 = r1_;
    let _e79 = v0_;
    let _e83 = c[2];
    r3_ = mix(_e83.xyxy, _e79.zwzw, _e76.zzww);
    let _e88 = r3_;
    let _e91 = c[3];
    r1_ = max(_e88, _e91.xyxy);
    let _e96 = r2_;
    let _e99 = c[3];
    r2_ = max(_e96, _e99.xyxy);
    let _e104 = r2_;
    let _e108 = c[3];
    let _e109 = min(_e104.xyxy, _e108);
    o1_.z = _e109.z;
    o1_.w = _e109.w;
    let _e116 = r2_;
    let _e120 = c[3];
    let _e122 = min(_e116.zwzw, _e120.zwzw);
    o2_.x = _e122.x;
    o2_.y = _e122.y;
    let _e129 = r1_;
    let _e133 = c[3];
    let _e134 = min(_e129.xyxy, _e133);
    o2_.z = _e134.z;
    o2_.w = _e134.w;
    let _e141 = r1_;
    let _e145 = c[3];
    let _e147 = min(_e141.zwzw, _e145.zwzw);
    o3_.x = _e147.x;
    o3_.y = _e147.y;
    let _e154 = r0_;
    let _e162 = r0_;
    r1_ = ((_e154.wwww * vec4<f32>(0.45454547f, 0.54545456f, 0.6363636f, 0.72727275f)) + _e162.zzzz);
    let _e168 = r1_;
    let _e171 = v0_;
    let _e175 = c[2];
    r2_ = mix(_e175.xyxy, _e171.zwzw, _e168.xxyy);
    let _e180 = r1_;
    let _e183 = v0_;
    let _e187 = c[2];
    r3_ = mix(_e187.xyxy, _e183.zwzw, _e180.zzww);
    let _e192 = r3_;
    let _e195 = c[3];
    r1_ = max(_e192, _e195.xyxy);
    let _e200 = r2_;
    let _e203 = c[3];
    r2_ = max(_e200, _e203.xyxy);
    let _e208 = r2_;
    let _e212 = c[3];
    let _e213 = min(_e208.xyxy, _e212);
    o3_.z = _e213.z;
    o3_.w = _e213.w;
    let _e220 = r2_;
    let _e224 = c[3];
    let _e226 = min(_e220.zwzw, _e224.zwzw);
    o4_.x = _e226.x;
    o4_.y = _e226.y;
    let _e233 = r1_;
    let _e237 = c[3];
    let _e238 = min(_e233.xyxy, _e237);
    o4_.z = _e238.z;
    o4_.w = _e238.w;
    let _e245 = r1_;
    let _e249 = c[3];
    let _e251 = min(_e245.zwzw, _e249.zwzw);
    o5_.x = _e251.x;
    o5_.y = _e251.y;
    let _e258 = r0_;
    let _e267 = r0_;
    r0_ = ((_e258.wwww * vec4<f32>(0f, 0.8181818f, 0.90909094f, 1f).yyzz) + _e267.zzzz);
    let _e273 = r0_;
    let _e275 = v0_;
    let _e279 = c[2];
    r1_ = mix(_e279.xyxy, _e275.zwzw, _e273);
    let _e284 = r1_;
    let _e287 = c[3];
    r0_ = max(_e284, _e287.xyxy);
    let _e292 = r0_;
    let _e296 = c[3];
    let _e297 = min(_e292.xyxy, _e296);
    o5_.z = _e297.z;
    o5_.w = _e297.w;
    let _e305 = c[2];
    let _e309 = c[2];
    r0_.x = (_e305.wwww + _e309.zzzz).x;
    let _e316 = r0_;
    let _e319 = v0_;
    let _e323 = c[2];
    let _e324 = mix(_e323, _e319.zwzw, _e316.xxxx);
    r1_.x = _e324.x;
    r1_.y = _e324.y;
    let _e331 = r1_;
    let _e334 = c[3];
    let _e335 = max(_e331, _e334);
    r0_.x = _e335.x;
    r0_.y = _e335.y;
    let _e342 = r0_;
    let _e346 = c[3];
    o6_ = min(_e342.zwxy, _e346.zwzw);
    let _e352 = c[1];
    let _e356 = v0_;
    o0_.x = (-(_e352.xxxx) + _e356.xxxx).x;
    let _e364 = c[1];
    let _e367 = v0_;
    o0_.y = (_e364.yyyy + _e367.yyyy).y;
    let _e378 = vec4<f32>(0f, 0.8181818f, 0.90909094f, 1f).xyxw;
    o0_.z = _e378.z;
    o0_.w = _e378.w;
    let _e389 = vec4<f32>(0f, 0.8181818f, 0.90909094f, 1f).xxxx;
    let _e394 = textureSampleLevel(t0_, s0_, _e389.xy, _e389.w);
    r0_ = _e394;
    let _e397 = r0_;
    o7_.x = _e397.xxxx.x;
    let _e407 = vec4<f32>(0f, 0.8181818f, 0.90909094f, 1f).xxxx;
    o7_.y = _e407.y;
    o7_.z = _e407.z;
    o7_.w = _e407.w;
    let _e416 = o0_;
    let _e418 = o1_;
    let _e420 = o2_;
    let _e422 = o3_;
    let _e424 = o4_;
    let _e426 = o5_;
    let _e428 = o6_;
    let _e430 = o7_;
    return Output(_e416, _e418, _e420, _e422, _e424, _e426, _e428, _e430);
}
