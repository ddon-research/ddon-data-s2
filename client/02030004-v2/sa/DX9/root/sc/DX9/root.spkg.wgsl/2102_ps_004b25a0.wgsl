struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e22 = v2_;
    let _e27 = textureSample(t0_, s0_, _e22.xy);
    r0_ = _e27;
    let _e30 = r0_;
    let _e34 = c[6];
    r0_.x = (_e30.wwww * _e34.wwww).x;
    let _e42 = c[6];
    r1_.w = _e42.wwww.w;
    let _e48 = r0_;
    let _e51 = r1_;
    let _e56 = c[4];
    r0_.y = ((_e48.wwww * -(_e51.wwww)) + _e56.xxxx).y;
    let _e64 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e64.yyyy >= vec4(0f)));
    let _e84 = r1_;
    if ((((_e84.x < 0f) || (_e84.y < 0f)) || (_e84.z < 0f)) || (_e84.w < 0f)) {
        discard;
    }
    let _e104 = vPos;
    let _e106 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e104.xxyw);
    r0_.y = _e106.y;
    r0_.z = _e106.z;
    let _e113 = r0_;
    let _e117 = c[5];
    r0_.x = (_e113.xxxx * _e117.xxxx).x;
    let _e124 = r0_;
    let _e127 = c[8];
    let _e129 = (_e124 * _e127.xxyw);
    r0_.y = _e129.y;
    r0_.z = _e129.z;
    let _e136 = r0_;
    let _e137 = _e136.yzzw;
    let _e142 = textureSample(t1_, s1_, _e137.xy);
    r1_ = _e142;
    let _e145 = r0_;
    let _e148 = v0_;
    let _e151 = r1_;
    r0_.x = ((_e145.xxxx * _e148.wwww) + -(_e151.xxxx)).x;
    let _e160 = r0_;
    let _e164 = c[8];
    r0_.x = (_e160.xxxx + -(_e164.zzzz)).x;
    let _e172 = r0_;
    r0_ = (_e172.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e183 = r0_;
    if ((((_e183.x < 0f) || (_e183.y < 0f)) || (_e183.z < 0f)) || (_e183.w < 0f)) {
        discard;
    }
    let _e197 = vFace;
    let _e199 = v1_;
    let _e202 = v1_;
    let _e206 = select(_e202, -(_e199), (_e197 >= vec4(0f)));
    r0_.x = _e206.x;
    r0_.y = _e206.y;
    r0_.z = _e206.z;
    let _e215 = r0_;
    let _e219 = c[2];
    let _e220 = (_e215.yyyy * _e219);
    r1_.x = _e220.x;
    r1_.y = _e220.y;
    r1_.z = _e220.z;
    let _e229 = r0_;
    let _e233 = c[1];
    let _e236 = r1_;
    let _e239 = ((_e229.xxxx * _e233.xyzz) + _e236.xyzz);
    r0_.x = _e239.x;
    r0_.y = _e239.y;
    r0_.w = _e239.w;
    let _e248 = r0_;
    let _e252 = c[3];
    let _e254 = r0_;
    let _e257 = ((_e248.zzzz * _e252) + _e254.xyww);
    r0_.x = _e257.x;
    r0_.y = _e257.y;
    r0_.z = _e257.z;
    let _e266 = r0_;
    r0_.z = ((_e266.zzzz * vec4<f32>(8f, 0.0866434f, 0f, 0f).xxxx) + vec4<f32>(8f, 0.0866434f, 0f, 0f).xxxx).z;
    let _e286 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e286.zzzz.w))).z;
    let _e296 = r0_;
    let _e298 = r0_;
    let _e307 = ((_e296 * _e298.zzzz) + vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz);
    oC0_.x = _e307.x;
    oC0_.y = _e307.y;
    let _e315 = c[7];
    r0_.x = vec4(log2(abs(_e315.wwww.w))).x;
    let _e325 = r0_;
    oC0_.z = saturate((_e325.xxxx * vec4<f32>(8f, 0.0866434f, 0f, 0f).yyyy)).z;
    let _e340 = c[9];
    oC0_.w = _e340.xxxx.w;
    let _e346 = oC0_;
    return Output(_e346);
}
