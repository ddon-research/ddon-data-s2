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
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> r5_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e9 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r0_.z = _e9.z;
    r0_.w = _e9.w;
    let _e22 = v0_;
    r1_.x = (vec4<f32>(32768f, 1f, 0f, 2f).xxxx * _e22.wwww).x;
    let _e29 = r1_;
    r1_.y = fract(_e29.xxxx).y;
    let _e36 = r1_;
    let _e40 = r1_;
    r1_.x = (-(_e36.yyyy) + _e40.xxxx).x;
    let _e47 = r1_;
    let _e51 = c[7];
    let _e55 = c[7];
    r1_.x = ((_e47.xxxx * _e51.xxxx) + _e55.yyyy).x;
    let _e66 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e66.y;
    r2_.z = _e66.z;
    r2_.w = _e66.w;
    let _e75 = r2_;
    let _e79 = c[7];
    let _e81 = (_e75.xyzz * _e79.zzzz);
    r1_.y = _e81.y;
    r1_.z = _e81.z;
    r1_.w = _e81.w;
    let _e91 = c[8];
    let _e93 = r2_;
    let _e96 = r1_;
    let _e98 = ((_e91 * _e93.yzzw) + _e96);
    r0_.x = _e98.x;
    r0_.y = _e98.y;
    let _e105 = r0_;
    let _e110 = textureSampleLevel(t0_, s0_, _e105.xy, _e105.w);
    r0_ = _e110;
    let _e113 = v0_;
    r3_ = ((_e113.xyzx * vec4<f32>(32768f, 1f, 0f, 2f).yyyz) + vec4<f32>(32768f, 1f, 0f, 2f).zzzy);
    let _e131 = r0_;
    let _e133 = r3_;
    r0_.y = vec4(dot(_e131, _e133)).y;
    let _e140 = r0_;
    let _e144 = c[2];
    r4_ = (_e140.yyyy * _e144);
    let _e148 = r1_;
    let _e153 = textureSampleLevel(t0_, s0_, _e148.xy, _e148.w);
    r5_ = _e153;
    let _e157 = c[8];
    let _e159 = r2_;
    let _e162 = r1_;
    let _e164 = ((_e157 * _e159.wzzw) + _e162);
    r1_.x = _e164.x;
    r1_.y = _e164.y;
    let _e171 = r5_;
    let _e173 = r3_;
    r0_.x = vec4(dot(_e171, _e173)).x;
    let _e180 = r0_;
    let _e184 = c[1];
    let _e186 = r4_;
    r2_ = ((_e180.xxxx * _e184) + _e186);
    let _e195 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r1_.z = _e195.z;
    r1_.w = _e195.w;
    let _e202 = r1_;
    let _e207 = textureSampleLevel(t0_, s0_, _e202.xy, _e202.w);
    r1_ = _e207;
    let _e210 = r1_;
    let _e212 = r3_;
    r0_.z = vec4(dot(_e210, _e212)).z;
    let _e219 = r0_;
    let _e223 = c[3];
    let _e225 = r2_;
    r1_ = ((_e219.zzzz * _e223) + _e225);
    let _e230 = r0_;
    o3_.x = _e230.x;
    o3_.y = _e230.y;
    o3_.z = _e230.z;
    let _e239 = r1_;
    let _e242 = c[4];
    r0_ = (_e239 + _e242);
    let _e247 = c[6];
    let _e250 = r0_;
    let _e254 = r0_;
    o0_.x = ((_e247.xxxx * -(_e250.wwww)) + _e254.xxxx).x;
    let _e263 = c[6];
    let _e266 = r0_;
    let _e269 = r0_;
    o0_.y = ((_e263.yyyy * _e266.wwww) + _e269.yyyy).y;
    let _e277 = r0_;
    let _e281 = c[5];
    o0_.z = (_e277.zzzz + _e281.zzzz).z;
    let _e288 = r0_;
    o0_.w = _e288.wwww.w;
    let _e294 = r0_;
    let _e295 = _e294.zwzw;
    o1_.x = _e295.x;
    o1_.y = _e295.y;
    o2_ = vec4<f32>(32768f, 1f, 0f, 2f).zzzy;
    o3_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e318 = v1_;
    o4_ = _e318.xyxy;
    let _e322 = o0_;
    let _e324 = o1_;
    let _e326 = o2_;
    let _e328 = o3_;
    let _e330 = o4_;
    return Output(_e322, _e324, _e326, _e328, _e330);
}
