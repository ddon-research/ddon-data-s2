struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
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
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o5_: vec4<f32>;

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
    r1_ = ((_e50.wwww * vec4<f32>(0.16666667f, 0.33333334f, 0.5f, 0.6666667f)) + _e58.zzzz);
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
    let _e163 = r0_;
    r0_.x = ((_e154.wwww * vec4<f32>(0f, 0.8333333f, 1f, 0f).yyyy) + _e163.zzzz).x;
    let _e171 = r0_;
    let _e174 = v0_;
    let _e178 = c[2];
    let _e179 = mix(_e178, _e174.zwzw, _e171.xxxx);
    r1_.x = _e179.x;
    r1_.y = _e179.y;
    let _e186 = r1_;
    let _e189 = c[3];
    let _e190 = max(_e186, _e189);
    r0_.x = _e190.x;
    r0_.y = _e190.y;
    let _e197 = r0_;
    let _e201 = c[3];
    let _e202 = min(_e197.xyxy, _e201);
    o3_.z = _e202.z;
    o3_.w = _e202.w;
    let _e210 = c[2];
    let _e214 = c[2];
    r0_.x = (_e210.wwww + _e214.zzzz).x;
    let _e221 = r0_;
    let _e224 = v0_;
    let _e228 = c[2];
    let _e229 = mix(_e228, _e224.zwzw, _e221.xxxx);
    r1_.x = _e229.x;
    r1_.y = _e229.y;
    let _e236 = r1_;
    let _e239 = c[3];
    let _e240 = max(_e236, _e239);
    r0_.x = _e240.x;
    r0_.y = _e240.y;
    let _e247 = r0_;
    let _e250 = c[3];
    let _e252 = min(_e247, _e250.zwzw);
    o4_.x = _e252.x;
    o4_.y = _e252.y;
    let _e260 = c[1];
    let _e264 = v0_;
    o0_.x = (-(_e260.xxxx) + _e264.xxxx).x;
    let _e272 = c[1];
    let _e275 = v0_;
    o0_.y = (_e272.yyyy + _e275.yyyy).y;
    let _e286 = vec4<f32>(0f, 0.8333333f, 1f, 0f).xyxz;
    o0_.z = _e286.z;
    o0_.w = _e286.w;
    let _e297 = vec4<f32>(0f, 0.8333333f, 1f, 0f).xxxx;
    o4_.z = _e297.z;
    o4_.w = _e297.w;
    let _e308 = vec4<f32>(0f, 0.8333333f, 1f, 0f).xxxx;
    let _e313 = textureSampleLevel(t0_, s0_, _e308.xy, _e308.w);
    r0_ = _e313;
    let _e316 = r0_;
    o5_.x = _e316.xxxx.x;
    let _e326 = vec4<f32>(0f, 0.8333333f, 1f, 0f).xxxx;
    o5_.y = _e326.y;
    o5_.z = _e326.z;
    o5_.w = _e326.w;
    let _e335 = o0_;
    let _e337 = o1_;
    let _e339 = o2_;
    let _e341 = o3_;
    let _e343 = o4_;
    let _e345 = o5_;
    return Output(_e335, _e337, _e339, _e341, _e343, _e345);
}
