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
var<private> v1_: vec4<f32>;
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
var<private> o0_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o7_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e9 = v0_;
    let _e13 = c[2];
    let _e14 = mix(_e13, _e9.zwzw, _e6.zzzz);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    let _e21 = r0_;
    let _e24 = c[3];
    let _e25 = max(_e21, _e24);
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e32 = r0_;
    let _e35 = c[3];
    let _e37 = min(_e32, _e35.zwzw);
    o1_.x = _e37.x;
    o1_.y = _e37.y;
    let _e45 = c[2];
    r0_.z = _e45.z;
    r0_.w = _e45.w;
    let _e52 = r0_;
    let _e60 = r0_;
    r1_ = ((_e52.wwww * vec4<f32>(0.11111111f, 0.22222222f, 0.33333334f, 0.44444445f)) + _e60.zzzz);
    let _e66 = r1_;
    let _e69 = v0_;
    let _e73 = c[2];
    r2_ = mix(_e73.xyxy, _e69.zwzw, _e66.xxyy);
    let _e78 = r1_;
    let _e81 = v0_;
    let _e85 = c[2];
    r3_ = mix(_e85.xyxy, _e81.zwzw, _e78.zzww);
    let _e90 = r3_;
    let _e93 = c[3];
    r1_ = max(_e90, _e93.xyxy);
    let _e98 = r2_;
    let _e101 = c[3];
    r2_ = max(_e98, _e101.xyxy);
    let _e106 = r2_;
    let _e110 = c[3];
    let _e111 = min(_e106.xyxy, _e110);
    o1_.z = _e111.z;
    o1_.w = _e111.w;
    let _e118 = r2_;
    let _e122 = c[3];
    let _e124 = min(_e118.zwzw, _e122.zwzw);
    o2_.x = _e124.x;
    o2_.y = _e124.y;
    let _e131 = r1_;
    let _e135 = c[3];
    let _e136 = min(_e131.xyxy, _e135);
    o2_.z = _e136.z;
    o2_.w = _e136.w;
    let _e143 = r1_;
    let _e147 = c[3];
    let _e149 = min(_e143.zwzw, _e147.zwzw);
    o3_.x = _e149.x;
    o3_.y = _e149.y;
    let _e156 = r0_;
    let _e164 = r0_;
    r0_ = ((_e156.wwww * vec4<f32>(0.5555556f, 0.6666667f, 0.7777778f, 0.8888889f)) + _e164.zzzz);
    let _e170 = r0_;
    let _e173 = v0_;
    let _e177 = c[2];
    r1_ = mix(_e177.xyxy, _e173.zwzw, _e170.xxyy);
    let _e182 = r0_;
    let _e185 = v0_;
    let _e189 = c[2];
    r2_ = mix(_e189.xyxy, _e185.zwzw, _e182.zzww);
    let _e194 = r2_;
    let _e197 = c[3];
    r0_ = max(_e194, _e197.xyxy);
    let _e202 = r1_;
    let _e205 = c[3];
    r1_ = max(_e202, _e205.xyxy);
    let _e210 = r1_;
    let _e214 = c[3];
    let _e215 = min(_e210.xyxy, _e214);
    o3_.z = _e215.z;
    o3_.w = _e215.w;
    let _e222 = r1_;
    let _e226 = c[3];
    let _e228 = min(_e222.zwzw, _e226.zwzw);
    o4_.x = _e228.x;
    o4_.y = _e228.y;
    let _e235 = r0_;
    let _e239 = c[3];
    let _e240 = min(_e235.xyxy, _e239);
    o4_.z = _e240.z;
    o4_.w = _e240.w;
    let _e248 = c[2];
    let _e252 = c[2];
    r0_.x = (_e248.wwww + _e252.zzzz).x;
    let _e259 = r0_;
    let _e262 = v0_;
    let _e266 = c[2];
    let _e267 = mix(_e266, _e262.zwzw, _e259.xxxx);
    r1_.x = _e267.x;
    r1_.y = _e267.y;
    let _e274 = r1_;
    let _e277 = c[3];
    let _e278 = max(_e274, _e277);
    r0_.x = _e278.x;
    r0_.y = _e278.y;
    let _e285 = r0_;
    let _e289 = c[3];
    o5_ = min(_e285.zwxy, _e289.zwzw);
    let _e295 = c[1];
    let _e299 = v0_;
    o0_.x = (-(_e295.xxxx) + _e299.xxxx).x;
    let _e307 = c[1];
    let _e310 = v0_;
    o0_.y = (_e307.yyyy + _e310.yyyy).y;
    let _e321 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e321.z;
    o0_.w = _e321.w;
    let _e334 = v1_;
    o6_ = (vec4<f32>(0f, 1f, 0f, 0f).yyxx * _e334.xyxx);
    o7_ = vec4<f32>(0f, 1f, 0f, 0f).yxxx;
    let _e346 = o0_;
    let _e348 = o1_;
    let _e350 = o2_;
    let _e352 = o3_;
    let _e354 = o4_;
    let _e356 = o5_;
    let _e358 = o6_;
    let _e360 = o7_;
    return Output(_e346, _e348, _e350, _e352, _e354, _e356, _e358, _e360);
}
