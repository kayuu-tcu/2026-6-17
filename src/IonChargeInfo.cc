#include "IonChargeInfo.hh"

#include "G4SystemOfUnits.hh"
#include "G4ios.hh"

namespace B2
{

IonChargeInfo::IonChargeInfo(G4int initialQ, G4int initialDQ)
  : fInitialQ(initialQ),
    fCurrentQ(initialQ),
    fCurrentDQ(initialDQ)
{
}

void IonChargeInfo::SetCurrentQ(G4int q)
{
  fCurrentQ = q;
}

void IonChargeInfo::SetCurrentDQ(G4int dQ)
{
  fCurrentDQ = dQ;
}

void IonChargeInfo::RecordChargeChange(G4int newQ,
                                       G4int newDQ,
                                       const G4ThreeVector& position)
{
  fCurrentQ = newQ;
  fCurrentDQ = newDQ;
  fLastChangePosition = position;
  ++fNChargeChanges;
}

// Original Print() body was commented out. The header declares Print() override,
// so an active definition is needed for the class vtable and dynamic_cast users.
void IonChargeInfo::Print() const
{
  G4cout << "IonChargeInfo: initialQ=" << fInitialQ
         << ", currentQ=" << fCurrentQ
         << ", currentDQ=" << fCurrentDQ
         << ", nChargeChanges=" << fNChargeChanges
         << ", lastChangePosition=("
         << fLastChangePosition.x() / mm << ", "
         << fLastChangePosition.y() / mm << ", "
         << fLastChangePosition.z() / mm << ") mm"
         << G4endl;
}

}  // namespace B2
