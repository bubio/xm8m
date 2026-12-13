#ifndef XM8_DISK_MOUNT_TARGETS_H
#define XM8_DISK_MOUNT_TARGETS_H

#include "clidisk.h"
#include "diskmountsnapshot.h"

// Prepared VM destinations, independent of RA identity and request entry point.
// The caller validates every Mount before Apply, owns persistence/reset, and
// decides whether a failed Apply needs Restore. Keep never touches a drive.
class DiskMountTargets {
public:
	enum class Action { Keep, Eject, Mount };
	struct Drive {
		Action action = Action::Keep;
		std::string path;
		int bank = 0;
	};

	void Mount(const DiskSpec& spec)
	{
		SDL_assert(spec.drive >= 0 && spec.drive < 2);
		drives_[spec.drive] = {Action::Mount, spec.path, spec.bank};
	}
	void Eject(int drive)
	{
		SDL_assert(drive >= 0 && drive < 2);
		drives_[drive] = {Action::Eject, "", 0};
	}
	const Drive& operator[](int drive) const { return drives_[drive]; }
	bool Changes(int drive) const { return drives_[drive].action != Action::Keep; }
	bool IsPair() const { return Changes(0) && Changes(1); }

	DiskMountSnapshots Capture(DiskManager* const drives[]) const
	{
		if (!Changes(0) && !Changes(1)) return DiskMountSnapshots();
		return DiskMountSnapshots(drives, Changes(0) ? 0 : 1, Changes(1) ? 1 : 0);
	}

	bool Validate(DiskManager* const drives[], std::string *error) const
	{
		Drive layout[2] = {drives_[0], drives_[1]};
		for (int drive = 0; drive < 2; ++drive) {
			if (!Changes(drive) && drives[drive]->IsOpen()) {
				layout[drive] = {Action::Mount, drives[drive]->GetPath(), drives[drive]->GetBank()};
			}
		}
		if (layout[0].action != Action::Mount || layout[1].action != Action::Mount ||
			layout[0].bank != layout[1].bank || layout[0].path != layout[1].path) return true;
		if (error != nullptr) *error = "the same D88 bank cannot be mounted in both drives";
		return false;
	}

	bool Apply(DiskManager* const drives[]) const
	{
		// Flush both outgoing disks before either bank is read. The same
		// writable bank can move from one drive to the other.
		for (int drive = 0; drive < 2; ++drive) {
			if (Changes(drive)) drives[drive]->Close();
		}
		for (int drive = 1; drive >= 0; --drive) {
			const Drive& target = drives_[drive];
			if (target.action == Action::Mount &&
				!drives[drive]->Open(target.path.c_str(), target.bank)) return false;
		}
		return true;
	}

	bool ApplyOrRestore(DiskManager* const drives[], std::string *error) const
	{
		if (!Validate(drives, error)) return false;
		const auto before = Capture(drives);
		if (Apply(drives)) return true;
		if (error != nullptr) *error = "failed to insert D88 media";
		if (!before.Restore(drives) && error != nullptr)
			*error += "; previous disks could not be restored";
		return false;
	}

private:
	Drive drives_[2];
};

#endif
