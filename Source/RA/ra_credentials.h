#ifndef XM8_RA_CREDENTIALS_H
#define XM8_RA_CREDENTIALS_H

#include <memory>
#include <string>

namespace Xm8Ra {

struct RaCredentials {
	std::string username;
	std::string token;
};

enum class RaCredentialRead { Loaded, Missing, Unavailable };

class RaCredentialsStore {
public:
	virtual ~RaCredentialsStore() = default;

	virtual bool Save(const RaCredentials& credentials, std::string *error) = 0;
	// A known account can recover its OS token if the local username hint is missing.
	virtual RaCredentialRead Read(RaCredentials *credentials, std::string *error,
		const std::string& username_if_hint_missing = {}) const = 0;
	bool Load(RaCredentials *credentials, std::string *error) const
	{
		return Read(credentials, error) == RaCredentialRead::Loaded;
	}
	virtual bool Delete(std::string *error) = 0;
	virtual void ClearSecret(RaCredentials *credentials) const = 0;
};

class RaPlatformCredentialsStore final : public RaCredentialsStore {
public:
	explicit RaPlatformCredentialsStore(const std::string& ra_root);

	bool Save(const RaCredentials& credentials, std::string *error) override;
	RaCredentialRead Read(RaCredentials *credentials, std::string *error,
		const std::string& username_if_hint_missing = {}) const override;
	bool Delete(std::string *error) override;
	void ClearSecret(RaCredentials *credentials) const override;

private:
	std::string UsernameHintPath() const;

	std::string ra_root_;
};

std::unique_ptr<RaCredentialsStore> CreatePlatformRaCredentialsStore(
	const std::string& ra_root);

} // namespace Xm8Ra

#endif
