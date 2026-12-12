struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> o4_: vec4<f32>;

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
    r0_ = ((_e50.wwww * vec4<f32>(0.2f, 0.4f, 0.6f, 0.8f)) + _e58.zzzz);
    let _e64 = r0_;
    let _e67 = v0_;
    let _e71 = c[2];
    r1_ = mix(_e71.xyxy, _e67.zwzw, _e64.xxyy);
    let _e76 = r0_;
    let _e79 = v0_;
    let _e83 = c[2];
    r2_ = mix(_e83.xyxy, _e79.zwzw, _e76.zzww);
    let _e88 = r2_;
    let _e91 = c[3];
    r0_ = max(_e88, _e91.xyxy);
    let _e96 = r1_;
    let _e99 = c[3];
    r1_ = max(_e96, _e99.xyxy);
    let _e104 = r1_;
    let _e108 = c[3];
    let _e109 = min(_e104.xyxy, _e108);
    o1_.z = _e109.z;
    o1_.w = _e109.w;
    let _e116 = r1_;
    let _e120 = c[3];
    let _e122 = min(_e116.zwzw, _e120.zwzw);
    o2_.x = _e122.x;
    o2_.y = _e122.y;
    let _e129 = r0_;
    let _e133 = c[3];
    let _e134 = min(_e129.xyxy, _e133);
    o2_.z = _e134.z;
    o2_.w = _e134.w;
    let _e142 = c[2];
    let _e146 = c[2];
    r0_.x = (_e142.wwww + _e146.zzzz).x;
    let _e153 = r0_;
    let _e156 = v0_;
    let _e160 = c[2];
    let _e161 = mix(_e160, _e156.zwzw, _e153.xxxx);
    r1_.x = _e161.x;
    r1_.y = _e161.y;
    let _e168 = r1_;
    let _e171 = c[3];
    let _e172 = max(_e168, _e171);
    r0_.x = _e172.x;
    r0_.y = _e172.y;
    let _e179 = r0_;
    let _e183 = c[3];
    o3_ = min(_e179.zwxy, _e183.zwzw);
    let _e189 = c[1];
    let _e193 = v0_;
    o0_.x = (-(_e189.xxxx) + _e193.xxxx).x;
    let _e201 = c[1];
    let _e204 = v0_;
    o0_.y = (_e201.yyyy + _e204.yyyy).y;
    let _e215 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e215.z;
    o0_.w = _e215.w;
    let _e226 = vec4<f32>(0f, 1f, 0f, 0f).xxxx;
    let _e231 = textureSampleLevel(t0_, s0_, _e226.xy, _e226.w);
    r0_ = _e231;
    let _e234 = r0_;
    o4_.x = _e234.xxxx.x;
    let _e244 = vec4<f32>(0f, 1f, 0f, 0f).xxxx;
    o4_.y = _e244.y;
    o4_.z = _e244.z;
    o4_.w = _e244.w;
    let _e253 = o0_;
    let _e255 = o1_;
    let _e257 = o2_;
    let _e259 = o3_;
    let _e261 = o4_;
    return Output(_e253, _e255, _e257, _e259, _e261);
}
