// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "nPhysicsStruct.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathQuaternion.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsMathVector4.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nPhysics::RIGID_BODY_DATA::dampingVelocity(nPhysics::RIGID_BODY_INFORMATION& information, nPhysics::RIGID_BODY_STATUS& status, const nPhysics::UPDATE_RIGID_BODY_CONFIG& config) {
    DDON_STUB("nPhysics::RIGID_BODY_DATA::dampingVelocity")
    /* stub */
}

void nPhysics::RIGID_BODY_DATA::update(const nPhysics::DELTA_VELOCITY& delta_velocity, nPhysics::RIGID_BODY_INFORMATION& information, nPhysics::RIGID_BODY_STATUS& status, const nPhysics::UPDATE_RIGID_BODY_CONFIG& config) {
    if (status.check_state(nPhysics::RIGID_BODY_STATUS::STATE_SLEEP | nPhysics::RIGID_BODY_STATUS::STATE_FIXED | nPhysics::RIGID_BODY_STATUS::STATE_KEY_FRAME | nPhysics::RIGID_BODY_STATUS::STATE_DISABLE)) {
        return;
    }
    if (get_layer() != 127) {
        status.add_state(nPhysics::RIGID_BODY_STATUS::STATE_GROUND);
    } else {
        status.remove_state(nPhysics::RIGID_BODY_STATUS::STATE_GROUND);
    }
    LinearVelocity += delta_velocity.Linear;
    AngularVelocity += delta_velocity.Angular;
    dampingVelocity(information, status, config);
    if (!status.check_state(nPhysics::RIGID_BODY_STATUS::STATE_SLEEP)) {
        update();
    }
}

__attribute__((weak)) void nPhysics::CONTACT_PAIR::update(const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, const nPhysics::CONTACT_UPDATE_PARAMETER& parameter) {
    DDON_STUB("nPhysics::CONTACT_PAIR::update")
    /* stub */
}

void nPhysics::CONTACT_PAIR::add_contact(const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, const nPhysics::CONTACT_INFO& contact_info, const nPhysics::CONTACT_UPDATE_PARAMETER& parameter) {
    const nPhysics::Math::Matrix3 transform1(rigid_body1.Rotation.conjugate());
    const nPhysics::Math::Matrix3 transform2(rigid_body2.Rotation.conjugate());
    const nPhysics::Math::Vector3 world_relative_position1 = nPhysics::Math::Vector3(contact_info.Position1) - rigid_body1.Position;
    const nPhysics::Math::Vector3 world_relative_position2 = nPhysics::Math::Vector3(contact_info.Position2) - rigid_body2.Position;
    struct Local {
        // workaround
        __attribute__((used)) static inline nPhysics::Math::Vector3 transformNormal(const nPhysics::Math::Vector3& self, const nPhysics::Math::Matrix3& value) {
            nPhysics::Math::Vector3 result;
            result.mF32[0] = self.mF32[0] * value[0].mF32[0] + self.mF32[1] * value[1].mF32[0];
            result.mF32[0] = self.mF32[2] * value[2].mF32[0] + result.mF32[0];
            result.mF32[1] = self.mF32[0] * value[0].mF32[1] + self.mF32[1] * value[1].mF32[1];
            result.mF32[1] = self.mF32[2] * value[2].mF32[1] + result.mF32[1];
            result.mF32[2] = self.mF32[0] * value[0].mF32[2] + self.mF32[1] * value[1].mF32[2];
            result.mF32[2] = self.mF32[2] * value[2].mF32[2] + result.mF32[2];
            return result;
        }
    };
    const nPhysics::Math::Vector3 local_position1 = Local::transformNormal(world_relative_position1, transform1);
    const nPhysics::Math::Vector3 local_position2 = Local::transformNormal(world_relative_position2, transform2);
    const nPhysics::Math::Vector3 relative_velocity = rigid_body1.LinearVelocity
        - world_relative_position1.cross(rigid_body1.AngularVelocity)
        - rigid_body2.LinearVelocity
        + world_relative_position2.cross(rigid_body2.AngularVelocity);
    u32 output_index = 0;
    nPhysics::CONTACT* output_contact;
    if (Header.NumContact < 2) {
        output_index = Header.NumContact++;
    } else {
        nPhysics::Math::Vector3 position_distance[4];
        for (u32 i = 0; i < Header.NumContact; i++) {
            position_distance[i] = local_position1 - LocalPosition1[i];
            const f32 distance = position_distance[i].length2();
            if (distance < parameter.DistanceLimit) {
                LocalPosition1[i] = local_position1;
                LocalPosition2[i] = local_position2;
                WorldRelativePosition1[i] = world_relative_position1;
                WorldRelativePosition2[i] = world_relative_position2;
                PenetrationDepth[i] = contact_info.Distance;
                Contact[i].merge_contact_info(contact_info, relative_velocity);
                return;
            }
        }
        if (Header.NumContact == 2) {
            const nPhysics::Math::Vector3 cross = position_distance[1].cross(position_distance[0]);
            const nPhysics::Math::Vector3 cross_length2(fabsf(cross.dot(-nPhysics::Math::Vector3(contact_info.Normal))));
            if (cross_length2.getX() < 0.001f) {
                u32 overwrite_index;
                if (position_distance[0].length2() > position_distance[1].length2()) {
                    overwrite_index = 1;
                } else {
                    overwrite_index = 0;
                }
                LocalPosition1[overwrite_index] = local_position1;
                LocalPosition2[overwrite_index] = local_position2;
                WorldRelativePosition1[overwrite_index] = world_relative_position1;
                WorldRelativePosition2[overwrite_index] = world_relative_position2;
                PenetrationDepth[overwrite_index] = contact_info.Distance;
                Contact[overwrite_index].merge_contact_info(contact_info, relative_velocity);
                return;
            }
        }
        u32 outside_index = 0;
        u32 outside_count = 0;
        u32 outside_vertex_index = 0;
        u32 inside_vertex_index = 0;
        nPhysics::Math::Vector3 edge[4];
        for (u32 i = 1; i < Header.NumContact; i++) {
            const u32 start_index = i - 1;
            const nPhysics::Math::Vector3 edge1 = LocalPosition1[i] - LocalPosition1[start_index];
            const nPhysics::Math::Vector3 edge2 = position_distance[start_index];
            const nPhysics::Math::Vector3 cross_axis = edge2.cross(edge1);
            const f32 dot_axis = cross_axis.dot(-LocalPosition1[start_index]);
            if (dot_axis > 0.0f) {
                outside_index = start_index;
                outside_count++;
                outside_vertex_index = start_index;
            } else {
                inside_vertex_index = start_index;
            }
            edge[start_index] = edge1;
        }
        {
            const u32 start_index = Header.NumContact - 1;
            const nPhysics::Math::Vector3 edge1 = LocalPosition1[0] - LocalPosition1[start_index];
            const nPhysics::Math::Vector3 edge2 = position_distance[start_index];
            const nPhysics::Math::Vector3 cross_axis = edge2.cross(edge1);
            const f32 dot_axis = cross_axis.dot(-LocalPosition1[start_index]);
            if (dot_axis > 0.0f) {
                outside_index = start_index;
                outside_count++;
                if (outside_vertex_index != 0) {
                    outside_vertex_index = start_index;
                }
            } else {
                inside_vertex_index = start_index;
            }
            edge[start_index] = edge1;
        }
        switch (outside_count) {
        case 0:
            return;
        case 1:
            if (Header.NumContact < 4) {
                output_index = outside_index + 1;
                for (u32 i = Header.NumContact; i > output_index; i--) {
                    copy(i - 1, i);
                }
                Header.NumContact++;
            } else {
                static const u32 triangle_vertex_index[4][2] = { { 1, 3 }, { 2, 0 }, { 3, 1 }, { 0, 2 } };
                static const u32 next_vertex_index[4] = { 1, 2, 3, 0 };
                static const u32 output_index_array[4][2] = { { 1, 0 }, { 2, 1 }, { 3, 2 }, { 0, 3 } };
                const u32* vertex_index = triangle_vertex_index[outside_index];
                const nPhysics::Math::Vector3 triangle1_edge1 = edge[vertex_index[0]];
                const nPhysics::Math::Vector3 triangle1_edge2 = position_distance[next_vertex_index[outside_index]];
                const nPhysics::Math::Vector3 triangle2_edge1 = -edge[vertex_index[1]];
                const nPhysics::Math::Vector3 triangle2_edge2 = position_distance[outside_index];
                const nPhysics::Math::Vector3 area_triangle1 = triangle1_edge2.cross(triangle1_edge1);
                const nPhysics::Math::Vector3 area_triangle2 = triangle2_edge2.cross(triangle2_edge1);
                const bool flag = area_triangle1.length2() > area_triangle2.length2();
                output_index = output_index_array[outside_index][flag];
            }
            break;
        case 2:
            output_index = outside_vertex_index;
            break;
        case 3:
            switch (inside_vertex_index) {
            case 0:
                output_index = 2;
                break;
            case 2:
                copy(3, 0);
                output_index = 1;
                break;
            case 3:
                copy(3, 2);
                output_index = 1;
                break;
            }
            break;
        case 4:
            return;
        }
    }
    output_contact = &Contact[output_index];
    LocalPosition1[output_index] = local_position1;
    LocalPosition2[output_index] = local_position2;
    WorldRelativePosition1[output_index] = world_relative_position1;
    WorldRelativePosition2[output_index] = world_relative_position2;
    PenetrationDepth[output_index] = contact_info.Distance;
    output_contact->set_contact_info(contact_info, relative_velocity);
}

__attribute__((weak)) void nPhysics::CONTACT::merge_contact_info(const nPhysics::CONTACT_INFO& contact_info, const nPhysics::Math::Vector3& relative_velocity) {
    DDON_STUB("nPhysics::CONTACT::merge_contact_info")
    /* stub */
}

__attribute__((weak)) void nPhysics::CONTACT::set_contact_info(const nPhysics::CONTACT_INFO& contact_info, const nPhysics::Math::Vector3& relative_velocity) {
    DDON_STUB("nPhysics::CONTACT::set_contact_info")
    /* stub */
}

inline void nPhysics::CONTACT_PAIR::copy(const u32 source_index, const u32 destination_index) {
    PenetrationDepth[destination_index] = PenetrationDepth[source_index];
    LocalPosition1[destination_index] = LocalPosition1[source_index];
    LocalPosition2[destination_index] = LocalPosition2[source_index];
    WorldRelativePosition1[destination_index] = WorldRelativePosition1[source_index];
    WorldRelativePosition2[destination_index] = WorldRelativePosition2[source_index];
    Contact[destination_index] = Contact[source_index];
}

