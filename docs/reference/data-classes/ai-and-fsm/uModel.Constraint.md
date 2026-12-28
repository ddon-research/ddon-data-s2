# `uModel::Constraint`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `uModel::Constraint : MtObject` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/XFramework/uModel.h` |
| Held by | `uModel::Joint::mpConstraint` |
| Reached from | [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md) |

## Fields

No data members.

## Values

The reconstruction's own `load` ran over 373 files of the resource classes that hold `uModel::Constraint`; no value of `uModel::Constraint` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `uActorModel::Constraint::setJointNo` (`recompilation/src/XFramework/uModelEx.cpp`)
- `uConstraint::cConstraint::getNextConstraint` (`recompilation/src/XFramework/uConstraint.cpp`)
- `uConstraint::cConstraint::getPrevConstraint` (`recompilation/src/XFramework/uConstraint.cpp`)
- `uConstraint::removeConstraint` (`recompilation/src/XFramework/uConstraint.cpp`)
- `uConstraint::setConstraint` (`recompilation/src/XFramework/uConstraint.cpp`)
- `uModel::Joint::setConstraint` (`recompilation/src/XFramework/uModelJoint.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md)

<!-- data-model:generated end -->
